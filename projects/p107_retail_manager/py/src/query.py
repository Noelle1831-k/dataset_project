"""Formatting helpers for state, inventory listing and SKU lookups."""

try:
    from . import store
except ImportError:
    import store


def sku_line(sku):
    profit = sku["revenue"] - sku["cogs"]
    return (
        "SKU %s qty=%d cost=%d price=%d sold=%d revenue=%d profit=%d"
        % (sku["id"], sku["qty"], sku["cost"], sku["price"], sku["sold"], sku["revenue"], profit)
    )


def state_line(state, used):
    status = "OK"
    if state.cash < 0:
        status = "BANKRUPT"
    return (
        "STATE day=%d cash=%d capacity=%d used=%d rep=%d staff=%d status=%s"
        % (state.day, state.cash, state.capacity, used, state.reputation, len(state.staff), status)
    )


def state_report(state):
    return [state_line(state, store.used_capacity(state))]


def sku_list(state):
    ids = sorted(state.skus.keys())
    lines = ["LIST %d" % len(ids)]
    for sku_id in ids:
        lines.append(sku_line(state.skus[sku_id]))
    return lines


def query_sku(state, sku_id):
    if sku_id not in state.skus:
        return None
    return sku_line(state.skus[sku_id])
