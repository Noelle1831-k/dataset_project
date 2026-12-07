"""Deterministic multi-key ranking of SKUs by revenue."""

from parser import ERR_ARGS, ERR_RANGE, ERR_STATE, arity, int_arg


def order(state):
    """Revenue descending, then SKU name ascending as the tie-break."""
    return sorted(state.skus.values(), key=lambda sku: (-sku.revenue, sku.name))


def top_k(state, k):
    rows = order(state)
    if k < len(rows):
        return rows[:k]
    return rows


def cmd_rank(state, tokens):
    if not arity(tokens, 2):
        return ERR_ARGS
    k = int_arg(tokens, 1)
    if k is None:
        return ERR_ARGS
    if k < 1:
        return ERR_RANGE
    if not state.ready:
        return ERR_STATE
    rows = top_k(state, k)
    lines = ["RANK %d" % len(rows)]
    pos = 1
    for sku in rows:
        lines.append("%d %s %d %d" % (pos, sku.name, sku.revenue, sku.sold))
        pos += 1
    return "\n".join(lines)


def leader(state):
    rows = order(state)
    return rows[0] if rows else None
