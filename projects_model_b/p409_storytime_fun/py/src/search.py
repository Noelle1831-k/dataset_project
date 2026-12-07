"""Predicate filtering and deterministic top-K ranking."""
from domain import THEMES, valid_status, valid_theme


def filter_stories(stories, theme=None, min_pages=None, max_pages=None,
                   age=None, status=None):
    """Scan the repository with short-circuit optional predicates."""
    matches = []
    for story in stories:
        if theme is not None and story.theme != theme:
            continue
        if status is not None and story.status != status:
            continue
        if min_pages is not None and story.pages < min_pages:
            continue
        if max_pages is not None and story.pages > max_pages:
            continue
        if age is not None and not (story.min_age <= age <= story.max_age):
            continue
        matches.append(story)
    matches.sort(key=lambda item: item.story_id)
    return matches


def rank_key(story):
    """Higher score/count/pages first, then lexical id for stable ties."""
    return (-story.score(), -story.rating_count, -story.pages, story.story_id)


def leaderboard(stories, limit):
    rated = [story for story in stories if story.rating_count > 0]
    rated.sort(key=rank_key)
    return rated[:limit]


def parse_filter(pairs):
    """Validate query keys; returns a criteria dict or an error code."""
    criteria = {"theme": None, "min_pages": None, "max_pages": None,
                "age": None, "status": None}
    if "theme" in pairs:
        if not valid_theme(pairs["theme"]):
            return None
        criteria["theme"] = pairs["theme"]
    if "status" in pairs:
        if not valid_status(pairs["status"]):
            return None
        criteria["status"] = pairs["status"]
    from lexer import parse_int
    for key in ("min_pages", "max_pages", "age"):
        if key in pairs:
            value = parse_int(pairs[key])
            if value is None or value < 0:
                return None
            criteria[key] = value
    return criteria
