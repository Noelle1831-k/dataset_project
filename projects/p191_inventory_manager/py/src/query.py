"""Filtering, lookup and record formatting for inventory queries."""

from parser import ERR_ARGS, ERR_NOENT, ERR_SKU, ERR_STATE, arity, valid_sku
from store import find_sku


def cmd_query(state, tokens):
    if not arity(tokens, 2):
        return ERR_ARGS
    if not valid_sku(tokens[1]):
        return ERR_SKU
    if not state.ready:
        return ERR_STATE
    sku = find_sku(state, tokens[1])
    if sku is None:
        return ERR_NOENT
    return "SKU %s onhand=%d avg_cost=%d sold=%d revenue=%d stockouts=%d demand=%d" % (
        sku.name,
        sku.on_hand,
        sku.avg_cost,
        sku.sold,
        sku.revenue,
        sku.stockouts,
        sku.demand,
    )


def matching(state, predicate):
    hits = []
    for name, sku in state.skus.items():
        if predicate(sku):
            hits.append(name)
    hits.sort()
    return hits


def low_stock(state, threshold):
    return matching(state, lambda sku: sku.on_hand < threshold)
