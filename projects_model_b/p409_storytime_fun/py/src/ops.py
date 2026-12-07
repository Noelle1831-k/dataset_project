"""Stateful story authoring operations and policy validation."""
from domain import add_rating, build_story, update_story, valid_ident
from lexer import missing, parse_int

ALLOWED = {
    "REGISTER": {"id", "title", "theme", "pages", "min_age", "max_age"},
    "UPDATE": {"id", "field", "value"},
    "REMOVE": {"id"},
    "RATE": {"id", "stars"},
    "ROLLBACK": {"n"},
    "FILTER": {"theme", "min_pages", "max_pages", "age", "status"},
    "LEADERBOARD": {"limit"},
    "REPORT": set(),
    "INSPECT": {"id"},
    "EXIT": set(),
}


def accepted_keys(command, pairs):
    allowed = ALLOWED.get(command)
    return allowed is not None and set(pairs) <= allowed


class OperationEngine:
    """Mutating commands; every success writes one journal snapshot."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, pairs):
        for key in ("id", "title", "theme", "pages", "min_age", "max_age"):
            if missing(pairs, key):
                return ["ERR BAD_ARG"]
        values = [parse_int(pairs[key]) for key in ("pages", "min_age", "max_age")]
        if None in values:
            return ["ERR BAD_ARG"]
        try:
            story = build_story(pairs["id"], pairs["title"], pairs["theme"], *values)
        except ValueError:
            return ["ERR BAD_ARG"]
        if self.registry.get(story.story_id) is not None:
            return ["ERR CONFLICT"]
        self.registry.add(story)
        self.journal.record("REGISTER", story.story_id, None, story.clone())
        return [f"OK REGISTER id={story.story_id} total={self.registry.active_count()}"]

    def update(self, pairs):
        if any(missing(pairs, key) for key in ("id", "field", "value")):
            return ["ERR BAD_ARG"]
        story = self.registry.get(pairs["id"])
        if story is None:
            return ["ERR NOT_FOUND"]
        try:
            updated = update_story(story, pairs["field"], pairs["value"])
        except ValueError:
            return ["ERR BAD_ARG"]
        self.journal.record("UPDATE", story.story_id, story.clone(), updated.clone())
        self.registry.add(updated)
        return [f"OK UPDATE id={story.story_id} field={pairs['field']} value={pairs['value']}"]

    def remove(self, pairs):
        if missing(pairs, "id"):
            return ["ERR BAD_ARG"]
        story = self.registry.remove(pairs["id"])
        if story is None:
            return ["ERR NOT_FOUND"]
        self.journal.record("REMOVE", story.story_id, story.clone(), None)
        return [f"OK REMOVE id={story.story_id} total={self.registry.active_count()}"]

    def rate(self, pairs):
        if missing(pairs, "id") or missing(pairs, "stars"):
            return ["ERR BAD_ARG"]
        story = self.registry.get(pairs["id"])
        if story is None:
            return ["ERR NOT_FOUND"]
        stars = parse_int(pairs["stars"])
        try:
            updated = add_rating(story, stars)
        except ValueError:
            return ["ERR BAD_ARG"]
        self.journal.record("RATE", story.story_id, story.clone(), updated.clone())
        self.registry.add(updated)
        return [f"OK RATE id={story.story_id} stars={stars} "
                f"score={updated.score()} ratings={updated.rating_count}"]

    def rollback(self, pairs):
        if missing(pairs, "n"):
            return ["ERR BAD_ARG"]
        count = parse_int(pairs["n"])
        if count is None or count < 1:
            return ["ERR BAD_ARG"]
        if not self.journal.undo(self.registry, count):
            return ["ERR EMPTY"]
        return [f"OK ROLLBACK n={count} active={self.registry.active_count()}"]
