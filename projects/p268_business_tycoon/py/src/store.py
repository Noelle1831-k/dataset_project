"""Company state container, aggregate scans and snapshot cloning."""

MAX_EMPLOYEES = 64
MAX_SKUS = 64
LEVEL_CAP = 9
MARKET_UNIT = 5000


class State:
    """Mutable company state shared by every command module."""

    def __init__(self):
        self.initialized = False
        self.cash = 0
        self.capacity = 0
        self.tick = 0
        self.marketing = 0
        self.profit = 0
        self.revenue = 0
        self.employees = {}
        self.skus = {}

    def reset(self, cash, capacity):
        """INIT semantics: wipe every counter and drop all entities."""
        self.initialized = True
        self.cash = cash
        self.capacity = capacity
        self.tick = 0
        self.marketing = 0
        self.profit = 0
        self.revenue = 0
        self.employees = {}
        self.skus = {}

    def level(self):
        """Demand tier derived from cumulative advertising spend."""
        tier = self.marketing // MARKET_UNIT
        if tier > LEVEL_CAP:
            return LEVEL_CAP
        return tier

    def stock_total(self):
        """Total units held across all SKUs (counts toward capacity)."""
        total = 0
        for rec in self.skus.values():
            total += rec["qty"]
        return total

    def basis_total(self):
        """Total remaining cost basis in cents."""
        total = 0
        for rec in self.skus.values():
            total += rec["basis"]
        return total

    def payroll(self):
        """Sum of all salaries, paid once per tick."""
        total = 0
        for rec in self.employees.values():
            total += rec["salary"]
        return total

    def sku_keys(self):
        """Deterministic ascending SKU ordering for every scan."""
        return sorted(self.skus.keys())

    def emp_ids(self):
        """Deterministic ascending employee id ordering."""
        return sorted(self.employees.keys())

    def clone(self):
        """Deep copy used as a rollback snapshot."""
        copy = State()
        copy.initialized = self.initialized
        copy.cash = self.cash
        copy.capacity = self.capacity
        copy.tick = self.tick
        copy.marketing = self.marketing
        copy.profit = self.profit
        copy.revenue = self.revenue
        for emp_id, rec in self.employees.items():
            copy.employees[emp_id] = dict(rec)
        for key, rec in self.skus.items():
            copy.skus[key] = dict(rec)
        return copy

    def restore(self, other):
        """Overwrite this state in place from a previously cloned snapshot."""
        self.initialized = other.initialized
        self.cash = other.cash
        self.capacity = other.capacity
        self.tick = other.tick
        self.marketing = other.marketing
        self.profit = other.profit
        self.revenue = other.revenue
        self.employees = {}
        for emp_id, rec in other.employees.items():
            self.employees[emp_id] = dict(rec)
        self.skus = {}
        for key, rec in other.skus.items():
            self.skus[key] = dict(rec)
