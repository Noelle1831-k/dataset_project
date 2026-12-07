"""Stateful retail operations, policies and threshold alerts."""

from domain import DomainError, StoreState, valid_sku
from journal import JournalLog
from registry import ProductRegistry


class OperationEngine:
    """Coordinates store state, catalog mutations and the replay journal."""

    def __init__(self):
        self.state = StoreState()
        self.registry = ProductRegistry()
        self.journal = JournalLog()

    def require_ready(self):
        """Reject domain commands until INIT has established a store."""
        if not self.state.ready:
            raise DomainError("STATE")

    def initialize(self, cash, capacity, staff):
        """Reset all state and create a fresh journal baseline."""
        self.state = StoreState(cash, capacity, staff)
        self.state.ready = True
        self.registry = ProductRegistry()
        self.journal.reset(self.state, self.registry)
        return "OK INIT cash=%d capacity=%d staff=%d day=0" % (cash, capacity, staff)

    def stock(self, sku, qty, cost, price):
        """Restock one SKU, enforcing capacity and available cash."""
        sku = sku.lower()
        if not valid_sku(sku):
            raise DomainError("ARG")
        total = self.registry.total_stock()
        if total + qty > self.state.capacity:
            raise DomainError("CAPACITY")
        outlay = qty * cost
        if outlay > self.state.cash:
            raise DomainError("FUNDS")
        self.state.cash -= outlay
        product = self.registry.restock(sku, qty, cost, price)
        self.journal.commit(self.state, self.registry)
        total += qty
        return "OK STOCK sku=%s stock=%d cash=%d" % (product.sku, total, self.state.cash)

    def tick(self, demand, staff, marketing):
        """Advance one day using integer price scores and capped sales."""
        self.require_ready()
        products = self.registry.products()
        scores = [10000 // product.price for product in products]
        total_score = sum(scores)
        effective = demand + staff * 10 + marketing // 100
        revenue = 0
        cogs = 0
        sold_units = 0
        for product, score in zip(products, scores):
            potential = effective * score // total_score if total_score else 0
            sold = min(product.qty, potential)
            product.qty -= sold
            sold_units += sold
            revenue += sold * product.price
            cogs += sold * product.cost
            self.state.sold_by_sku[product.sku] = self.state.sold_by_sku.get(product.sku, 0) + sold
        expenses = cogs + staff * 500 + marketing + 1000
        self.state.day += 1
        self.state.staff = staff
        self.state.cash += revenue - expenses
        self.state.revenue += revenue
        self.state.expense += expenses
        self.state.units_sold += sold_units
        self.journal.commit(self.state, self.registry)
        lines = ["OK TICK day=%d sold=%d revenue=%d profit=%d cash=%d" % (
            self.state.day, sold_units, revenue, revenue - expenses, self.state.cash)]
        if self.state.cash < 0:
            lines.append("ALERT low_cash")
        if self.registry.total_stock() < self.state.capacity // 10:
            lines.append("ALERT low_stock")
        return lines

    def rollback(self, steps):
        """Restore a prior snapshot and report the restored checkpoint."""
        self.require_ready()
        state, registry = self.journal.rollback(steps)
        self.state = state
        self.registry = registry
        return "OK ROLLBACK day=%d cash=%d stock=%d cursor=%d" % (
            self.state.day, self.state.cash, self.registry.total_stock(), self.journal.cursor)
