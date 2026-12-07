"""Predicate filtering, deterministic sorting, and top-K group rankings."""

from domain import MAX_VALUE, require_token, row_line
from lexer import LineError, parse_int, parse_options
from metrics import numeric_stats

SORT_FIELDS = frozenset(("id", "value", "group", "tag"))
MAX_LIMIT = 300


def select(registry, group=None, tag=None, min_value=0, max_value=MAX_VALUE):
    """Select records satisfying all inclusive predicates, ordered by id."""
    chosen = []
    for record in registry.ordered():
        if group is not None and record.group != group:
            continue
        if tag is not None and record.tag != tag:
            continue
        if record.value < min_value or record.value > max_value:
            continue
        chosen.append(record)
    return chosen


def sort_records(records, field):
    """Sort ascending with id as the final deterministic tie-break."""
    if field == "id":
        return sorted(records, key=lambda rec: rec.oid)
    if field == "value":
        return sorted(records, key=lambda rec: (rec.value, rec.oid))
    if field == "group":
        return sorted(records, key=lambda rec: (rec.group, rec.oid))
    return sorted(records, key=lambda rec: (rec.tag, rec.oid))


def _filter_setup(args):
    options = parse_options(args, {"group", "tag", "min", "max", "sort", "limit"})
    group = require_token(options["group"], "BAD_GROUP") if "group" in options else None
    tag = require_token(options["tag"], "BAD_TAG") if "tag" in options else None
    low = parse_int(options.get("min", "0"), 0, MAX_VALUE, "BAD_ARG")
    high = parse_int(options.get("max", str(MAX_VALUE)), 0, MAX_VALUE, "BAD_ARG")
    if low > high:
        raise LineError("BAD_ARG")
    field = options.get("sort", "id")
    if field not in SORT_FIELDS:
        raise LineError("BAD_ARG")
    limit = parse_int(options.get("limit", str(MAX_LIMIT)), 0, MAX_LIMIT, "BAD_ARG")
    return group, tag, low, high, field, limit


def filter_lines(registry, args):
    """Render a filter result, separating matched total from shown rows."""
    group, tag, low, high, field, limit = _filter_setup(args)
    matched = select(registry, group, tag, low, high)
    rows = sort_records(matched, field)[:limit]
    lines = ["FILTER matched=%d shown=%d" % (len(matched), len(rows))]
    lines.extend(row_line(record) for record in rows)
    lines.append("END")
    return lines


def leaderboard_lines(registry, args):
    """Rank groups by descending integer mean, then ascending group name."""
    options = parse_options(args, {"k", "min_count"})
    k = parse_int(options.get("k", "5"), 1, 100, "BAD_ARG")
    minimum = parse_int(options.get("min_count", "1"), 0, 100, "BAD_ARG")
    groups = {}
    for record in registry.ordered():
        groups.setdefault(record.group, []).append(record)
    ranked = []
    for name, records in groups.items():
        if len(records) >= minimum:
            stats = numeric_stats(records)
            ranked.append((name, len(records), stats["mean"], stats["median"]))
    ranked.sort(key=lambda item: (-item[2], item[0]))
    shown = ranked[:k]
    lines = ["LEADERBOARD groups=%d" % len(shown)]
    for position, (name, count, mean, median) in enumerate(shown, 1):
        lines.append("RANK pos=%d group=%s count=%d mean=%d median=%d" % (
            position, name, count, mean, median
        ))
    lines.append("END")
    return lines
