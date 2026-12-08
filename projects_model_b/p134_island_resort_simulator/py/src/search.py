"""Facility filtering, multi-key sorting, and leaderboard slicing."""
from domain import KINDS

SORTS = ("appeal", "capacity", "cost", "id")


def select(facilities, kind="all", sort_key="appeal", limit=3):
    """Filter by category and return a stable top-K ordering."""
    filtered = facilities
    if kind != "all":
        filtered = [item for item in facilities if item.kind == kind]
    if sort_key == "id":
        ordered = sorted(filtered, key=lambda item: item.fid)
    else:
        ordered = sorted(filtered, key=lambda item: (-getattr(item, sort_key), item.fid))
    if limit < 0:
        return []
    return ordered[:limit]


def render_top(rows):
    """Render leaderboard rows in the line protocol."""
    lines = ["TOP n=%d" % len(rows)]
    for rank, item in enumerate(rows, 1):
        lines.append("FACILITY rank=%d id=%s kind=%s appeal=%d capacity=%d cost=%d"
                     % (rank, item.fid, item.kind, item.appeal, item.capacity, item.cost))
    return lines


def valid_kind(kind):
    """Accept the aggregate wildcard or one concrete category."""
    return kind == "all" or kind in KINDS


def valid_sort(sort_key):
    """Accept only documented leaderboard orderings."""
    return sort_key in SORTS
