"""Stateful retail operations, demands, policy limits and undo entry points."""

from domain import (
    CAPITAL_MAX,
    PRICE_MAX,
    REPUTATION_MAX,
    STOCK_MAX,
    DomainError,
    StoreState,
    clamp,
    equity_value,
    validate_bounds,
)
from journal import JournalLog
from registry import Registry


def trunc_div(value, divisor):
    """Divide toward zero so Python matches C, C++ and JavaScript exactly."""
    if value >= 0:
        return value // divisor
    return -((-value) // divisor)


class OperationEngine:
    """Own live state, repository, journal and management policies."""

    def __init__(self):
        self.state = StoreState()
        self.registry = Registry(self.state)
        self.journal = JournalLog()

    def ensure_active(self):
        """Guard commands that require an already initialized store."""
        if not self.state.initialized:
            raise DomainError("ERR STATE")

    def initialize(self, capital, reputation):
        """Reset the store and its complete undo lineage."""
        if capital < 0 or capital > CAPITAL_MAX:
            raise DomainError("ERR ARG")
        if reputation < 0 or reputation > REPUTATION_MAX:
            raise DomainError("ERR ARG")
        self.state = StoreState(
            capital=capital,
            reputation=reputation,
            tick=0,
            initialized=True,
            products={},
        )
        self.registry.attach(self.state)
        self.journal.reset(self.state, "INIT")
        return self.state

    def open_product(self, sku, price, cost, stock):
        """Open a product and finance its initial stock from capital."""
        self.ensure_active()
        validate_bounds(price, cost, stock)
        outlay = cost * stock
        if outlay > self.state.capital:
            raise DomainError("ERR CAPITAL")
        item = self.registry.add(sku, price, cost, stock)
        self.state.capital -= outlay
        self.journal.record(self.state, "OPEN " + sku)
        return item

    def update_product(self, sku, price, stock):
        """Apply an absolute price/stock revision with cost-basis settlement."""
        self.ensure_active()
        if price is None and stock is None:
            raise DomainError("ERR SYNTAX")
        item = self.registry.get(sku)
        if price is not None and (price < 1 or price > PRICE_MAX):
            raise DomainError("ERR ARG")
        if stock is not None and (stock < 0 or stock > STOCK_MAX):
            raise DomainError("ERR ARG")
        new_stock = item.stock if stock is None else stock
        delta = new_stock - item.stock
        if delta > 0:
            outlay = delta * item.cost
            if outlay > self.state.capital:
                raise DomainError("ERR CAPITAL")
            self.state.capital -= outlay
        elif delta < 0:
            self.state.capital += (-delta) * item.cost
        if price is not None:
            item.price = price
        item.stock = new_stock
        self.journal.record(self.state, "UPDATE " + sku)
        return item

    def _demand(self, item, reputation):
        """Compute one deterministic non-negative demand quantity."""
        spread = (item.price - item.cost) * 100
        markup_pct = trunc_div(spread, item.price)
        factor = 120 - trunc_div(markup_pct, 2)
        attraction = 200 + reputation // 5
        raw = attraction * factor
        if raw <= 0:
            return 0
        return raw // 10000

    def step(self, ticks):
        """Advance ticks and return aggregate sales counters."""
        self.ensure_active()
        if ticks < 1 or ticks > 1000:
            raise DomainError("ERR ARG")
        sold_total = 0
        revenue_total = 0
        margin_total = 0
        stockout_total = 0
        for _ in range(ticks):
            self.state.tick += 1
            start_reputation = self.state.reputation
            tick_sold = 0
            tick_stockouts = 0
            for item in self.registry.sorted_products():
                demand = self._demand(item, start_reputation)
                sold = demand if demand < item.stock else item.stock
                if demand > item.stock:
                    tick_stockouts += 1
                if sold <= 0:
                    continue
                revenue = sold * item.price
                margin = sold * (item.price - item.cost)
                item.stock -= sold
                item.sold += sold
                item.revenue += revenue
                item.margin += margin
                self.state.capital += revenue
                tick_sold += sold
                sold_total += sold
                revenue_total += revenue
                margin_total += margin
            if tick_sold > 0:
                self.state.reputation += min(200, tick_sold * 2)
            self.state.reputation -= 120 * tick_stockouts
            self.state.reputation = clamp(
                self.state.reputation, 0, REPUTATION_MAX
            )
            stockout_total += tick_stockouts
        self.journal.record(self.state, "STEP " + str(ticks))
        return {
            "ticks": ticks,
            "sold": sold_total,
            "revenue": revenue_total,
            "margin": margin_total,
            "stockouts": stockout_total,
        }

    def rollback(self, steps):
        """Restore an earlier snapshot and truncate the abandoned branch."""
        self.ensure_active()
        if steps < 1 or steps > 1000:
            raise DomainError("ERR ARG")
        state = self.journal.rollback(steps)
        self.state = state
        self.registry.attach(self.state)
        return self.state

    def summarize(self):
        """Expose top-level counters to the report formatter."""
        return {
            "tick": self.state.tick,
            "products": self.registry.count(),
            "capital": self.state.capital,
            "inventory": self.registry.inventory_value(),
            "equity": equity_value(self.state),
            "reputation": self.state.reputation,
            "history": self.journal.depth(),
            "events": self.journal.events,
        }
