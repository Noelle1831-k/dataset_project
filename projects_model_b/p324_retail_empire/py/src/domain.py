"""Retail entities, constants, and pure domain arithmetic."""
from dataclasses import dataclass, field

MAX_STORES = 64
MAX_SKUS = 32
MAX_STOCK = 100000


@dataclass
class Sku:
    name: str
    qty: int
    avg_cost: int
    price: int = 0


@dataclass
class Store:
    sid: str
    region: str
    initial_cash: int
    cash: int
    revenue: int = 0
    units: int = 0
    days: int = 0
    lift_bps: int = 0
    lift_days: int = 0
    items: dict = field(default_factory=dict)


def make_store(sid, region, initial_cash):
    """Build a validated store with no inventory."""
    return Store(sid=sid, region=region, initial_cash=initial_cash, cash=initial_cash)


def get_sku(store, name):
    """Return a SKU record or None."""
    return store.items.get(name)


def add_stock(store, name, qty, unit_cost):
    """Merge a purchase into a SKU using non-negative weighted averaging."""
    item = store.items.get(name)
    if item is None:
        item = Sku(name=name, qty=qty, avg_cost=unit_cost)
        store.items[name] = item
    else:
        total_qty = item.qty + qty
        item.avg_cost = (item.qty * item.avg_cost + qty * unit_cost) // total_qty
        item.qty = total_qty
    if item.qty > MAX_STOCK:
        return False
    store.cash -= qty * unit_cost
    return True


def inventory_value(store):
    """Book value of remaining stock in cents."""
    total = 0
    for item in store.items.values():
        total += item.qty * item.avg_cost
    return total


def stock_units(store):
    """Total physical units on hand."""
    return sum(item.qty for item in store.items.values())


def net_profit(store):
    """Cash plus inventory book value minus the opening cash."""
    return store.cash + inventory_value(store) - store.initial_cash


def demand_for(item):
    """Integer demand curve with a 2.5x-cost reference price."""
    reference = item.avg_cost * 5 // 2
    band = reference // 4
    if band < 1:
        band = 1
    if item.price <= reference:
        adjust = (reference - item.price) // band
    else:
        adjust = -((item.price - reference) // band)
    return max(1, min(20, 3 + adjust))


def sell_day(store):
    """Sell one day across sorted SKUs; return (revenue, units)."""
    revenue = 0
    units = 0
    for name in sorted(store.items):
        item = store.items[name]
        if item.price <= 0 or item.qty <= 0:
            continue
        demand = demand_for(item) + store.lift_bps // 250
        demand = max(1, min(20, demand))
        sold = min(item.qty, demand)
        item.qty -= sold
        revenue += sold * item.price
        units += sold
    store.cash += revenue
    store.revenue += revenue
    store.units += units
    return revenue, units
