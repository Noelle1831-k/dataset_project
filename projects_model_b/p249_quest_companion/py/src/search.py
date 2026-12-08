"""Predicate filtering, deterministic sorting, and top-K leaderboards."""

from domain import CATEGORIES, SORTS, STATUSES
from lexer import LexError, decode_nonnegative, valid_token


FILTER_KEYS = {
    "category", "status", "tag", "min_progress", "max_progress",
    "min_difficulty", "max_difficulty", "sort", "order", "limit",
}


def parse_filters(fields):
    """Decode filter options and check inclusive bounds."""
    for key in fields:
        if key not in FILTER_KEYS:
            raise LexError("ARG")
    category = fields.get("category")
    if category is not None:
        category = category.upper()
        if category not in CATEGORIES:
            raise LexError("ENUM")
    status = fields.get("status")
    if status is not None:
        status = status.upper()
        if status not in STATUSES:
            raise LexError("ENUM")
    tag = fields.get("tag")
    if tag is not None:
        tag = tag.lower()
        if not valid_token(tag, 12):
            raise LexError("TAG")
    low_progress = decode_nonnegative(fields["min_progress"]) if "min_progress" in fields else 0
    high_progress = decode_nonnegative(fields["max_progress"]) if "max_progress" in fields else 10000
    low_difficulty = decode_nonnegative(fields["min_difficulty"]) if "min_difficulty" in fields else 1
    high_difficulty = decode_nonnegative(fields["max_difficulty"]) if "max_difficulty" in fields else 5
    if low_progress > high_progress or not (0 <= low_progress <= high_progress <= 10000):
        raise LexError("RANGE")
    if low_difficulty > high_difficulty or not (1 <= low_difficulty <= high_difficulty <= 5):
        raise LexError("RANGE")
    sort_key = fields.get("sort", "id").lower()
    if sort_key not in SORTS:
        raise LexError("ENUM")
    order = fields.get("order", "asc").lower()
    if order not in ("asc", "desc"):
        raise LexError("ENUM")
    limit = decode_nonnegative(fields["limit"]) if "limit" in fields else 100
    if not (1 <= limit <= 100):
        raise LexError("RANGE")
    return {
        "category": category,
        "status": status,
        "tag": tag,
        "low_progress": low_progress,
        "high_progress": high_progress,
        "low_difficulty": low_difficulty,
        "high_difficulty": high_difficulty,
        "sort": sort_key,
        "order": order,
        "limit": limit,
    }


def matches(quest, criteria):
    """Apply all active predicates to one quest."""
    if criteria["category"] is not None and quest.category != criteria["category"]:
        return False
    if criteria["status"] is not None and quest.status != criteria["status"]:
        return False
    if criteria["tag"] is not None and criteria["tag"] not in quest.tags:
        return False
    progress = quest.progress()
    if not (criteria["low_progress"] <= progress <= criteria["high_progress"]):
        return False
    if not (criteria["low_difficulty"] <= quest.difficulty <= criteria["high_difficulty"]):
        return False
    return True


def primary_value(quest, sort_key):
    """Numeric sort key for non-identifier sorts."""
    if sort_key == "progress":
        return quest.progress()
    if sort_key == "score":
        return quest.score()
    return quest.difficulty


def sort_quests(quests, sort_key, order):
    """Sort with an ascending-id tie break in both directions."""
    if sort_key == "id":
        return sorted(quests, key=lambda q: q.id, reverse=(order == "desc"))
    if order == "desc":
        return sorted(quests, key=lambda q: (-primary_value(q, sort_key), q.id))
    return sorted(quests, key=lambda q: (primary_value(q, sort_key), q.id))


def filter_quests(quests, fields):
    """Parse criteria, filter, sort, then enforce the result limit."""
    criteria = parse_filters(fields)
    selected = [quest for quest in quests if matches(quest, criteria)]
    ordered = sort_quests(selected, criteria["sort"], criteria["order"])
    return ordered[:criteria["limit"]]


LEADERBOARD_KEYS = {"metric", "top"}


def leaderboard(quests, fields):
    """Rank quests by a descending metric and return (rows, metric)."""
    for key in fields:
        if key not in LEADERBOARD_KEYS:
            raise LexError("ARG")
    if "metric" not in fields:
        raise LexError("ARG")
    metric = fields["metric"].lower()
    if metric not in ("progress", "score", "difficulty"):
        raise LexError("ENUM")
    top = decode_nonnegative(fields["top"]) if "top" in fields else 5
    if not (1 <= top <= 20):
        raise LexError("RANGE")
    if metric == "progress":
        ordered = sorted(quests, key=lambda q: (-q.progress(), -q.progress(), q.id))
    elif metric == "score":
        ordered = sorted(quests, key=lambda q: (-q.score(), -q.progress(), q.id))
    else:
        ordered = sorted(quests, key=lambda q: (-q.difficulty, -q.progress(), q.id))
    return ordered[:top], metric


def metric_value(quest, metric):
    """Read the ranking value for one metric."""
    if metric == "progress":
        return quest.progress()
    if metric == "score":
        return quest.score()
    return quest.difficulty
