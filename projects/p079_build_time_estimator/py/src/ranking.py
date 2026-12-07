"""Deterministic filtering and multi-key ranking of build estimates."""

import parser
import query


def compare_rows(left, right):
    """Order by elapsed ascending, then identifier ascending."""
    if left[1] < right[1]:
        return -1
    if left[1] > right[1]:
        return 1
    if left[0] < right[0]:
        return -1
    if left[0] > right[0]:
        return 1
    return 0


def sorted_rows(store, max_total, limit):
    """Filter, sort, and truncate without mutating store state."""
    rows = query.filter_by_limit(store, max_total)
    rows.sort(key=lambda pair: (pair[1], pair[0]))
    if limit < len(rows):
        return rows[:limit]
    return rows


def cmd_rank(store, args):
    """Validate RANK arguments and emit count plus id:elapsed pairs."""
    if len(args) != 2:
        return "ERR ARG"
    max_total = parser.parse_nonneg(args[0])
    limit = parser.parse_nonneg(args[1])
    if max_total is None or limit is None:
        return "ERR ARG"
    rows = sorted_rows(store, max_total, limit)
    if not rows:
        return "OK RANK 0"
    parts = ["OK RANK " + str(len(rows))]
    index = 0
    while index < len(rows):
        ident, elapsed = rows[index]
        parts.append(ident + ":" + str(elapsed))
        index += 1
    return " ".join(parts)
