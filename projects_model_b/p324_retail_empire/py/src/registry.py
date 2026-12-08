"""Indexed store repository and aggregate counters."""
from domain import MAX_STORES, net_profit, stock_units


class Registry:
    """Owns the active stores for one simulation session."""

    def __init__(self):
        self.stores = {}

    def find(self, sid):
        """Look up a store by identifier."""
        return self.stores.get(sid)

    def add(self, store):
        """Insert a store, rejecting duplicate ids and capacity overflow."""
        if store.sid in self.stores:
            return "EXISTS"
        if len(self.stores) >= MAX_STORES:
            return "CAPACITY"
        self.stores[store.sid] = store
        return None

    def remove(self, sid):
        """Remove a store if present."""
        return self.stores.pop(sid, None)

    def reset(self):
        """Discard all stores before a journal replay."""
        self.stores = {}

    def count(self):
        """Number of live stores."""
        return len(self.stores)

    def ordered(self):
        """Stores in canonical id order."""
        return [self.stores[sid] for sid in sorted(self.stores)]

    def totals(self):
        """Aggregate net, revenue, units and stock counters."""
        net = 0
        revenue = 0
        units = 0
        stock = 0
        for store in self.stores.values():
            net += net_profit(store)
            revenue += store.revenue
            units += store.units
            stock += stock_units(store)
        return {
            "count": len(self.stores),
            "net": net,
            "revenue": revenue,
            "units": units,
            "stock": stock,
        }
