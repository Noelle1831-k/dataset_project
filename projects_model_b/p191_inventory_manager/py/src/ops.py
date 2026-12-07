"""Stateful inventory operations and purchasing policy rules."""

from dataclasses import dataclass

from domain import (DomainError, MAX_MONEY, MAX_UNITS, build_item,
                    weighted_cost)
from journal import JournalLog
from registry import Registry


@dataclass
class EngineState:
    capacity: int = 0
    budget: int = 0
    cash: int = 0
    revenue: int = 0
    cogs: int = 0
    demand: int = 0
    filled: int = 0
    stockouts: int = 0
    initialized: bool = False


class OperationEngine:
    """Coordinates the repository, aggregate state and undo journal."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()
        self.state = EngineState()

    def reset(self, capacity, budget):
        self.registry = Registry()
        self.journal = JournalLog()
        self.state = EngineState(capacity, budget, budget,
                                 0, 0, 0, 0, 0, True)

    def ensure_active(self):
        if not self.state.initialized:
            raise DomainError("STATE")

    def add(self, sku, price, cost, reorder):
        self.ensure_active()
        if self.registry.find(sku) is not None:
            raise DomainError("DUP")
        item = build_item(sku, price, cost, reorder)
        self.journal.record(self.state, None, sku)
        self.registry.add(item)
        return item

    def receive(self, sku, qty, unit_cost=None):
        self.ensure_active()
        item = self.registry.get(sku)
        if qty <= 0 or qty > MAX_UNITS:
            raise DomainError("ARG")
        incoming = item.unit_cost if unit_cost is None else unit_cost
        if incoming < 0 or incoming > MAX_MONEY:
            raise DomainError("ARG")
        purchase = qty * incoming
        if item.stock + qty > self.state.capacity:
            raise DomainError("CAPACITY")
        if purchase > self.state.cash:
            raise DomainError("FUNDS")
        self.journal.record(self.state, item, sku)
        item.unit_cost = weighted_cost(item.stock, item.unit_cost, qty, incoming)
        item.stock += qty
        item.received += qty
        self.state.cash -= purchase
        return item

    def sell(self, sku, qty, price=None):
        self.ensure_active()
        item = self.registry.get(sku)
        if qty <= 0 or qty > MAX_UNITS:
            raise DomainError("ARG")
        sale_price = item.price if price is None else price
        if sale_price < 0 or sale_price > MAX_MONEY:
            raise DomainError("ARG")
        self.journal.record(self.state, item, sku)
        filled = min(item.stock, qty)
        shortfall = qty - filled
        earned = filled * sale_price
        item.stock -= filled
        item.sold += filled
        item.stockouts += shortfall
        self.state.cash += earned
        self.state.revenue += earned
        self.state.cogs += filled * item.unit_cost
        self.state.demand += qty
        self.state.filled += filled
        self.state.stockouts += shortfall
        return item, filled, shortfall, earned

    def rollback(self, steps):
        self.ensure_active()
        self.journal.rollback(self, steps)
        return self.journal.size()
