"""Predicate filtering, canonical ordering and top-K leaderboards."""

from lexer import LexError, decode_enum, decode_int
from domain import CATEGORIES, QTY_MAX, VALUE_MAX, status_of, STATUS_ACTIVE, STATUS_EXPIRED

FILTER_KEYS = ("cat", "min_qty", "max_value", "status")
SORT_KEYS = ("value", "qty", "total")
STATUSES = (STATUS_ACTIVE, STATUS_EXPIRED)


def parse_filter(pairs, clock):
    """Validate FILTER predicates; absent keys mean 'match everything'."""
    predicates = {}
    for key in pairs:
        if key not in FILTER_KEYS:
            raise LexError("BAD_ARG")
    if "cat" in pairs:
        predicates["cat"] = decode_enum(pairs["cat"], CATEGORIES)
    if "min_qty" in pairs:
        predicates["min_qty"] = decode_int(pairs["min_qty"], 0, QTY_MAX)
    if "max_value" in pairs:
        predicates["max_value"] = decode_int(pairs["max_value"], 0, VALUE_MAX)
    if "status" in pairs:
        predicates["status"] = decode_enum(pairs["status"], STATUSES)
    return predicates


def matches(item, predicates, clock):
    """Conjunctive predicate evaluation with short-circuit guards."""
    if "cat" in predicates and item.category != predicates["cat"]:
        return False
    if "min_qty" in predicates and item.qty < predicates["min_qty"]:
        return False
    if "max_value" in predicates and item.value > predicates["max_value"]:
        return False
    if "status" in predicates and status_of(item, clock) != predicates["status"]:
        return False
    return True


def select(registry, predicates, clock):
    """Filtered selection in ascending id order."""
    chosen = []
    for item in registry.ordered():
        if matches(item, predicates, clock):
            chosen.append(item)
    return chosen


def render_filter(chosen, clock):
    """Render the FILTER block: header plus one ITEM line per hit."""
    lines = ["OK FILTER count=%d" % len(chosen)]
    for item in chosen:
        lines.append("ITEM " + item.describe(clock))
    return lines


def score_of(item, sort_key):
    """Leaderboard metric, all integer."""
    if sort_key == "qty":
        return item.qty
    if sort_key == "total":
        return item.total()
    return item.value


def parse_leaderboard(pairs):
    """Validate LEADERBOARD keys and return (k, sort_key)."""
    if "k" not in pairs:
        raise LexError("SYNTAX")
    for key in pairs:
        if key != "k" and key != "by":
            raise LexError("BAD_ARG")
    rank = decode_int(pairs["k"], 1, 64)
    sort_key = "value"
    if "by" in pairs:
        sort_key = decode_enum(pairs["by"], SORT_KEYS)
    return rank, sort_key


def leaderboard(registry, rank, sort_key):
    """Descending metric order with ascending id as the deterministic tie-break."""
    entries = list(registry.ordered())
    if not entries:
        raise LexError("EMPTY")
    scored = [(score_of(item, sort_key), item.item_id) for item in entries]
    scored.sort(key=lambda pair: (-pair[0], pair[1]))
    shown = scored[:rank]
    lines = ["OK LEADERBOARD k=%d shown=%d" % (rank, len(shown))]
    position = 1
    for score, item_id in shown:
        lines.append("RANK pos=%d id=%s score=%d" % (position, item_id, score))
        position += 1
    return lines
