"""State transitions for inventory procurement, pricing and staffing."""

try:
    from . import parser
    from . import store
except ImportError:
    import parser
    import store


def stock(state, sku_id, qty, unit_cost):
    if not state.ready:
        return "STATE"
    if not parser.valid_id(sku_id):
        return "ARG"
    if not parser.in_range(qty, 1, parser.MAX_QTY):
        return "ARG"
    if not parser.in_range(unit_cost, 1, parser.MAX_COST):
        return "ARG"
    sku = store.find_sku(state, sku_id)
    used = store.used_capacity(state)
    if used + qty > state.capacity:
        return "CAPACITY"
    total = qty * unit_cost
    if total > state.cash:
        return "CASH"
    if sku is None:
        sku = store.make_sku(sku_id)
        sku["qty"] = qty
        sku["cost"] = unit_cost
        state.skus[sku_id] = sku
    else:
        old_qty = sku["qty"]
        old_cost = sku["cost"]
        sku["cost"] = (old_qty * old_cost + qty * unit_cost) // (old_qty + qty)
        sku["qty"] = old_qty + qty
    state.cash -= total
    return None


def set_price(state, sku_id, price):
    if not state.ready:
        return "STATE"
    if not parser.valid_id(sku_id):
        return "ARG"
    if not parser.in_range(price, 1, parser.MAX_PRICE):
        return "ARG"
    sku = store.find_sku(state, sku_id)
    if sku is None:
        return "NO_SKU"
    sku["price"] = price
    return None


def staff(state, emp_id, wage):
    if not state.ready:
        return "STATE"
    if not parser.valid_id(emp_id):
        return "ARG"
    if not parser.in_range(wage, 0, parser.MAX_WAGE):
        return "ARG"
    if wage == 0:
        if emp_id not in state.staff:
            return "NO_EMP"
        del state.staff[emp_id]
        return None
    if emp_id not in state.staff and len(state.staff) >= parser.MAX_STAFF:
        return "LIMIT"
    state.staff[emp_id] = wage
    return None
