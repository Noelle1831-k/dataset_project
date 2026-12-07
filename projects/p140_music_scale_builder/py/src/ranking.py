"""Deterministic multi-key ranking of scales and top-K projection."""

from parser import failure

TOP_LIMIT = 50


def rank_key(scale):
    return (-scale.count(), -scale.span(), scale.root, scale.id)


def ordered_scales(state):
    rows = list(state.scales)
    rows.sort(key=rank_key)
    return rows


def top_scales(state, req):
    if not req.arity(2):
        return failure(req)
    limit = req.ranged(1, 1, TOP_LIMIT)
    if req.error:
        return failure(req)
    rows = ordered_scales(state)
    selected = min(limit, len(rows))
    lines = []
    for position in range(selected):
        scale = rows[position]
        lines.append("RANK %d %s %d %d" % (position + 1, scale.id, scale.count(), scale.span()))
    lines.append("TOP %d" % selected)
    return "\n".join(lines)
