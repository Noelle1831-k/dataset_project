"""Predicate filtering, deterministic ordering, and top-K projection."""
from lexer import ELEMENTS, LexError, decode_int
from domain import tier_for

FILTER_FIELDS = ("element", "tier", "defeated", "name")
TIER_RANK = {"normal": 0, "elite": 1, "boss": 2}


def matches(monster, field, value):
    """Evaluate one equality predicate using canonical typed values."""
    if field == "element":
        return monster.element == value
    if field == "tier":
        return monster.tier == value
    if field == "defeated":
        return monster.defeated == decode_int(value)
    if field == "name":
        return monster.name == value
    return False


def sort_value(monster, key):
    """Map a sortable field name to a parity-safe scalar."""
    if key == "tier":
        return TIER_RANK[monster.tier]
    if key == "def":
        return monster.defense
    return getattr(monster, key)


def filter_records(reg, pairs):
    """Filter the registry and return rendered records plus a count footer."""
    allowed = {"field", "value", "sort", "order", "topk"}
    if set(pairs) - allowed:
        raise LexError("filter key")
    field = pairs.get("field")
    value = pairs.get("value")
    if (field is None) != (value is None):
        raise LexError("filter pair")
    if field is not None:
        if field not in FILTER_FIELDS:
            raise LexError("filter field")
        if field in ("element", "tier") and value not in (ELEMENTS if field == "element" else TIER_RANK):
            raise LexError("filter value")
        if field == "defeated":
            decode_int(value)
    sort = pairs.get("sort", "id")
    if sort not in ("id", "name", "hp", "atk", "def", "reward", "tier", "defeated"):
        raise LexError("sort")
    order = pairs.get("order", "asc")
    if order not in ("asc", "desc"):
        raise LexError("order")
    topk = decode_int(pairs.get("topk", "20"))
    if topk < 1:
        raise LexError("topk")
    rows = [m for m in reg.monsters.values()
            if field is None or matches(m, field, value)]
    rows.sort(key=lambda m: m.id)
    rows.sort(key=lambda m: sort_value(m, sort), reverse=order == "desc")
    shown = rows[:topk]
    lines = [monster.line() for monster in shown]
    lines.append("COUNT shown=%d total=%d" % (len(shown), len(rows)))
    return lines
