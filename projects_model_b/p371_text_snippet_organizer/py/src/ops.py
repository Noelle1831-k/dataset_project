"""Stateful command policies for catalog mutation and queries."""

from domain import (MAX_BODY, MAX_DESC, MAX_TITLE, build_snippet, normalize_tags)
from lexer import CommandError, require_keys, token_text
from metrics import build_report
from search import run_search


class OperationEngine:
    """Coordinates repository, journal and read-side services."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, args):
        """Build and insert one snippet, recording its inverse deletion."""
        require_keys(args, ("id", "title", "body", "tags"), ("desc",))
        tags = normalize_tags(args["tags"])
        desc = token_text(args.get("desc", "-"), 1, MAX_DESC)
        item = build_snippet(args["id"], args["title"], args["body"], desc, tags,
                             self.registry.next_seq())
        if self.registry.exists(item.id):
            raise CommandError("EXISTS")
        self.registry.add(item)
        self.journal.record("REGISTER", item)
        return ["OK REGISTER %s score=%d" % (item.id, item.score)]

    def update(self, args):
        """Replace selected fields, preserving creation sequence and counters."""
        require_keys(args, ("id",), ("title", "body", "tags", "desc"))
        if len(args) == 1:
            raise CommandError("ARG")
        old = self.registry.get(args["id"])
        title = token_text(args.get("title", old.title), 1, MAX_TITLE)
        body = token_text(args.get("body", old.body), 1, MAX_BODY)
        desc = token_text(args.get("desc", old.desc), 1, MAX_DESC)
        tags = normalize_tags(args["tags"]) if "tags" in args else list(old.tags)
        candidate = build_snippet(old.id, title, body, desc, tags, old.seq)
        candidate.rev = old.rev + 1
        self.registry.replace(candidate)
        self.journal.record("UPDATE", old)
        return ["OK UPDATE %s score=%d rev=%d" %
                (candidate.id, candidate.score, candidate.rev)]

    def remove(self, args):
        """Delete an existing id and retain enough state for undo."""
        require_keys(args, ("id",))
        old = self.registry.get(args["id"])
        self.registry.remove(old.id)
        self.journal.record("REMOVE", old)
        return ["OK REMOVE %s" % old.id]

    def rollback(self, args):
        """Atomically revert the requested number of mutations."""
        require_keys(args, (), ("steps",))
        steps = _decode_steps(args)
        applied = self.journal.rollback(self.registry, steps)
        return ["OK ROLLBACK steps=%d" % applied]

    def search(self, args):
        """Execute a filtered, ranked catalog scan."""
        return run_search(self.registry.all_items(), args)

    def report(self, args):
        """Render aggregate statistics for the live catalog."""
        return build_report(self.registry.all_items(), args)

    def inspect(self, args):
        """Render every stable field of one snippet."""
        require_keys(args, ("id",))
        item = self.registry.get(args["id"])
        return ["SNIPPET id=%s title=%s body=%s len=%d tags=%s desc=%s "
                "score=%d rev=%d seq=%d" %
                (item.id, item.title, item.body, len(item.body), item.tags_text(),
                 item.desc, item.score, item.rev, item.seq)]


def _decode_steps(args):
    """Decode a bounded rollback distance with a default of one."""
    if "steps" not in args:
        return 1
    raw = args["steps"]
    if not raw.isdigit() or len(raw) > 4:
        raise CommandError("ARG")
    value = int(raw)
    if value < 1 or value > 256:
        raise CommandError("ARG")
    return value
