"""Indexed deal repository plus realized-revenue counters."""

from domain import MAX_DEALS, Deal, clone_deal
from lexer import LexError


class Registry:
    """Primary key index over deals, preserving registration order."""

    def __init__(self):
        self._by_id = {}
        self._order = []
        self.closed_revenue = 0
        self.closed_units = 0

    def add(self, deal):
        """Insert a new deal, rejecting duplicates and overflow."""
        if deal.deal_id in self._by_id:
            raise LexError("ERR DUP_ID", deal.deal_id)
        if len(self._order) >= MAX_DEALS:
            raise LexError("ERR LIMIT", "capacity")
        self._by_id[deal.deal_id] = deal
        self._order.append(deal.deal_id)
        return deal

    def get(self, deal_id):
        """Lookup by identity, raising NOT_FOUND when absent."""
        deal = self._by_id.get(deal_id)
        if deal is None:
            raise LexError("ERR NOT_FOUND", deal_id)
        return deal

    def find(self, deal_id):
        """Lookup by identity returning None instead of raising."""
        return self._by_id.get(deal_id)

    def all_deals(self):
        """Live deals in registration order."""
        return [self._by_id[key] for key in self._order]

    def size(self):
        """Number of registered deals."""
        return len(self._order)

    def count_status(self, status):
        """Count deals currently in the requested status."""
        total = 0
        for deal in self.all_deals():
            if deal.status == status:
                total += 1
        return total

    def snapshot(self):
        """Deep copy of every deal plus the revenue accumulators."""
        return ([clone_deal(deal) for deal in self.all_deals()], self.closed_revenue, self.closed_units)

    def restore(self, snapshot):
        """Reinstall a previously captured snapshot."""
        deals, revenue, units = snapshot
        self._by_id = {}
        self._order = []
        for deal in deals:
            copy = clone_deal(deal)
            self._by_id[copy.deal_id] = copy
            self._order.append(copy.deal_id)
        self.closed_revenue = revenue
        self.closed_units = units

    def credit(self, deal):
        """Move a deal into realized revenue."""
        self.closed_revenue += deal.amount
        self.closed_units += deal.units

    def debit(self, deal):
        """Remove a deal's contribution from realized revenue."""
        self.closed_revenue -= deal.amount
        self.closed_units -= deal.units
