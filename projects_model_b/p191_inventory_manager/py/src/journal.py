"""Transactional history snapshots and rollback replay."""

from dataclasses import dataclass

from domain import DomainError


@dataclass
class Snapshot:
    sku: str
    existed: bool
    item: object
    cash: int
    revenue: int
    cogs: int
    demand: int
    filled: int
    stockouts: int


class JournalLog:
    """Append-only undo log for successful state mutations."""

    def __init__(self):
        self.entries = []

    def clear(self):
        self.entries = []

    def size(self):
        return len(self.entries)

    def record(self, state, item, sku):
        clone = item.clone() if item is not None else None
        self.entries.append(Snapshot(
            sku, item is not None, clone, state.cash, state.revenue,
            state.cogs, state.demand, state.filled, state.stockouts))

    def rollback(self, engine, steps):
        if steps <= 0 or steps > len(self.entries):
            raise DomainError("ROLLBACK")
        for _ in range(steps):
            entry = self.entries.pop()
            state = engine.state
            if entry.existed:
                engine.registry.put(entry.item.clone())
            else:
                engine.registry.remove(entry.sku)
            state.cash = entry.cash
            state.revenue = entry.revenue
            state.cogs = entry.cogs
            state.demand = entry.demand
            state.filled = entry.filled
            state.stockouts = entry.stockouts
