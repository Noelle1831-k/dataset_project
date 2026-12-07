"""Predicate filtering, range scans, multi-key sorting and top-K ranking."""

from lexer import LexError, parse_int, parse_keyword, parse_name, split_options
from metrics import format_row, rank_line

FILTER_KEYS = {"cat", "min", "max", "status", "sort", "top"}
LEADERBOARD_KEYS = {"top", "metric"}
SORT_KEYS = {"name", "spent", "budget", "util", "overspend"}
STATUS_KEYS = {"under", "exact", "over"}
METRIC_KEYS = {"spent", "overspend", "util"}
MAX_TOP = 100
DEFAULT_TOP = 5


def metric_value(category, metric):
    if metric == "spent":
        return category.spent
    if metric == "util":
        return category.util()
    return category.overspend()


def sort_categories(items, key):
    """Sort numerically descending or by name ascending, tie-breaking on name."""
    if key == "name":
        return sorted(items, key=lambda item: item.name)
    return sorted(items, key=lambda item: (-metric_value(item, key), item.name))


def select(repo, opts):
    minimum = parse_int(opts["min"], 0, 10_000_000_000_00) if "min" in opts else None
    maximum = parse_int(opts["max"], 0, 10_000_000_000_00) if "max" in opts else None
    wanted = parse_name(opts["cat"]) if "cat" in opts else None
    status = parse_keyword(opts["status"], STATUS_KEYS) if "status" in opts else None
    if minimum is not None and maximum is not None and minimum > maximum:
        raise LexError("RANGE")
    picked = []
    for item in repo.data.values():
        if wanted is not None and item.name != wanted:
            continue
        if minimum is not None and item.spent < minimum:
            continue
        if maximum is not None and item.spent > maximum:
            continue
        if status is not None and item.status() != status:
            continue
        picked.append(item)
    return picked


def run_filter(repo, args):
    """Apply a FILTER predicate and emit a header plus canonical rows."""
    opts = split_options(args, FILTER_KEYS)
    key = parse_keyword(opts["sort"], SORT_KEYS) if "sort" in opts else "name"
    limit = parse_int(opts["top"], 1, MAX_TOP) if "top" in opts else None
    picked = sort_categories(select(repo, opts), key)
    if limit is not None:
        picked = picked[:limit]
    lines = ["RESULT count=%d" % len(picked)]
    lines.extend(format_row(item) for item in picked)
    return lines


def run_leaderboard(repo, args):
    """Rank categories by the requested metric with deterministic ties."""
    opts = split_options(args, LEADERBOARD_KEYS)
    metric = parse_keyword(opts["metric"], METRIC_KEYS) if "metric" in opts else "overspend"
    limit = parse_int(opts["top"], 1, MAX_TOP) if "top" in opts else DEFAULT_TOP
    picked = sort_categories(list(repo.data.values()), metric)[:limit]
    lines = ["RESULT count=%d" % len(picked)]
    for position, item in enumerate(picked, start=1):
        lines.append(rank_line(position, item, metric_value(item, metric)))
    return lines
