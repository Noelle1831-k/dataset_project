"""Live territory container with snapshot support for undo."""

MAX_TERRITORIES = 256


class Territory:
    def __init__(self, ident, region, segment, product, quota):
        self.id = ident
        self.region = region
        self.segment = segment
        self.product = product
        self.quota = quota
        self.rep = "UNASSIGNED"
        self.revenue = 0
        self.customers = 0

    def clone(self):
        copy = Territory(self.id, self.region, self.segment, self.product, self.quota)
        copy.rep = self.rep
        copy.revenue = self.revenue
        copy.customers = self.customers
        return copy

    def attainment(self):
        if self.quota == 0:
            return 0
        return (self.revenue * 10000) // self.quota

    def is_assigned(self):
        return self.rep != "UNASSIGNED"

    def touch(self, revenue_delta, customer_delta):
        self.revenue += revenue_delta
        self.customers += customer_delta
        return self.revenue, self.customers


class Store:
    def __init__(self):
        self.items = {}

    def size(self):
        return len(self.items)

    def get(self, ident):
        return self.items.get(ident)

    def has(self, ident):
        return ident in self.items

    def insert(self, territory):
        if len(self.items) >= MAX_TERRITORIES:
            return False
        self.items[territory.id] = territory
        return True

    def erase(self, ident):
        if ident not in self.items:
            return None
        return self.items.pop(ident)

    def values(self):
        return list(self.items.values())

    def regions(self):
        seen = set()
        for territory in self.items.values():
            seen.add(territory.region)
        return seen
