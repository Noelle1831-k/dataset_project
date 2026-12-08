"""Predicate filtering, multi-key sorting, and top-K ranking."""

from domain import DomainError

SORTS = ("id", "score", "enemy")
ORDERS = ("asc", "desc")

def _bounded(fields, name, low, high):
    raw = fields.get(name)
    if raw is None:
        return None
    if not raw.isdigit():
        raise DomainError("BAD_ARG", f"{name} must be an integer")
    value = int(raw)
    if value < low or value > high:
        raise DomainError("RANGE", f"{name} outside {low}..{high}")
    return value

def matches(quest, fields):
    """Apply id, tier, and score-range predicates."""
    if "id" in fields and quest.qid != fields["id"]:
        return False
    tier = _bounded(fields, "tier", 1, 5)
    if tier is not None and quest.values["tier"] != tier:
        return False
    minimum = _bounded(fields, "min", 0, 10000)
    maximum = _bounded(fields, "max", 0, 10000)
    if minimum is not None and quest.score() < minimum:
        return False
    if maximum is not None and quest.score() > maximum:
        return False
    return True

def sort_rows(quests, mode, order):
    """Sort with explicit secondary id ordering for stable ties."""
    descending = order == "desc"
    if mode == "id":
        return sorted(quests, key=lambda q: q.qid, reverse=descending)
    if mode == "enemy":
        primary = lambda q: q.values["enemy"]
    else:
        primary = lambda q: q.score()
    if descending:
        return sorted(quests, key=lambda q: (-primary(q), q.qid))
    return sorted(quests, key=lambda q: (primary(q), q.qid))

def apply_filter(quests, fields):
    mode = fields.get("sort", "id")
    order = fields.get("order", "asc")
    if mode not in SORTS or order not in ORDERS:
        raise DomainError("BAD_ARG", "bad sort or order")
    selected = [quest for quest in quests if matches(quest, fields)]
    selected = sort_rows(selected, mode, order)
    top = _bounded(fields, "top", 1, 100)
    return selected[:top] if top is not None else selected

def leaderboard(quests, k):
    """Return hardest quests, score desc then id asc."""
    rows = sorted(quests, key=lambda q: (-q.score(), q.qid))
    return rows[:k]
