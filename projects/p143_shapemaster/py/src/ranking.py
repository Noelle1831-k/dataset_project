"""Deterministic multi-key ranking (area descending, id ascending)."""

import parser
import query
import store

RANK_LIMIT = 1000


def rank_key(shape):
    return (-store.shape_area(shape), shape["id"])


def ordered(state, group):
    """Sort selected shapes by area DESC then id ASC; stable and total."""
    items = query.select(state, group)
    items.sort(key=rank_key)
    return items


def cmd_rank(state, tokens):
    if len(tokens) < 1 or len(tokens) > 2:
        return "ERR SYNTAX"
    k = parser.parse_int(tokens[0])
    if k is None:
        return "ERR SYNTAX"
    if k < 1 or k > RANK_LIMIT:
        return "ERR RANGE"
    group, error = query.parse_group(tokens[1:])
    if error is not None:
        return "ERR " + error
    items = ordered(state, group)
    limit = k if k < len(items) else len(items)
    lines = ["RANK %d" % limit]
    rank = 1
    for shape in items:
        if rank > limit:
            break
        area = store.shape_area(shape)
        lines.append("%d %d %d" % (rank, shape["id"], area))
        rank += 1
    return "\n".join(lines)
