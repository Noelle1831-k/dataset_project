"""Stateful deal operations and life-cycle policy."""

from domain import assert_transition, build_deal
from lexer import LexError, decode_name, require_keys
from metrics import format_deal

REGISTER_FIELDS = ("id", "rep", "region", "amount", "units")
ID_FIELDS = ("id",)


class OperationEngine:
    """Applies validated commands and journals the state they replace."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal
        self.closed_total = 0
        self.refunded_total = 0

    def _commit(self, kind, target, snapshot, line):
        """Record one successful mutation and return the reply lines."""
        self.journal.record(kind, target, snapshot)
        return [line]

    def register(self, fields):
        """Create a fresh OPEN deal for a sales rep."""
        require_keys(fields, REGISTER_FIELDS)
        deal = build_deal(fields)
        snapshot = self.registry.snapshot()
        self.registry.add(deal)
        return self._commit("REGISTER", deal.deal_id, snapshot, "OK REGISTER " + deal.deal_id)

    def close(self, fields):
        """Transition an OPEN deal to CLOSED and realize its revenue."""
        require_keys(fields, ID_FIELDS)
        deal_id = decode_name(fields["id"], "id")
        deal = self.registry.get(deal_id)
        assert_transition(deal, "OPEN")
        snapshot = self.registry.snapshot()
        deal.status = "CLOSED"
        self.registry.credit(deal)
        self.closed_total += 1
        return self._commit("CLOSE", deal_id, snapshot, "OK CLOSE " + deal_id)

    def refund(self, fields):
        """Transition a CLOSED deal to REFUNDED and withdraw its revenue."""
        require_keys(fields, ID_FIELDS)
        deal_id = decode_name(fields["id"], "id")
        deal = self.registry.get(deal_id)
        assert_transition(deal, "CLOSED")
        snapshot = self.registry.snapshot()
        deal.status = "REFUNDED"
        self.registry.debit(deal)
        self.refunded_total += 1
        return self._commit("REFUND", deal_id, snapshot, "OK REFUND " + deal_id)

    def inspect(self, fields):
        """Render a single deal record."""
        require_keys(fields, ID_FIELDS)
        deal_id = decode_name(fields["id"], "id")
        if self.registry.find(deal_id) is None:
            raise LexError("ERR NOT_FOUND", deal_id)
        return [format_deal(self.registry.get(deal_id))]

    def rollback(self, fields):
        """Rewind the journal and reinstall the captured snapshot."""
        steps = self.journal.parse_depth(fields)
        snapshot, undone, seq = self.journal.rollback(steps)
        self.registry.restore(snapshot)
        self.closed_total = max(0, self.closed_total - undone)
        self.refunded_total = max(0, self.refunded_total - undone)
        return ["OK ROLLBACK undone=%d seq=%d" % (undone, seq)]
