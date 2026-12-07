"""Stateful loot operations: capacity policy, clock advance and journal replay."""

from lexer import LexError, decode_id, decode_int, require_keys
from domain import CAPACITY, CLOCK_MAX, build_item, validate_patch
from registry import Registry
from journal import JournalLog


class OperationEngine:
    """Owns the registry, the mutation journal and the simulated tick clock."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog(CAPACITY)
        self.clock = 0

    def register(self, pairs):
        """Insert a validated stack, enforcing duplicates and capacity first."""
        item = build_item(pairs, self.registry.next_sequence())
        if self.registry.has(item.item_id):
            raise LexError("DUP_ID")
        if self.registry.size() >= CAPACITY:
            raise LexError("CAPACITY")
        self.registry.insert(item)
        self.journal.record_create(item)
        return "OK REGISTER id=%s total=%d" % (item.item_id, self.registry.size())

    def update(self, pairs):
        """Patch quantity, value or expiry on an existing stack."""
        patch = validate_patch(pairs)
        item_id = decode_id(pairs["id"])
        current = self.registry.get(item_id)
        if current is None:
            raise LexError("NOT_FOUND")
        fresh = current.clone()
        for key in ("qty", "value", "expires"):
            if key in patch:
                setattr(fresh, key, patch[key])
        self.journal.record_update(item_id, current)
        self.registry.insert(fresh)
        return "OK UPDATE id=%s qty=%d value=%d expires=%d" % (
            item_id, fresh.qty, fresh.value, fresh.expires)

    def remove(self, pairs):
        """Delete a stack, journaling its full image for rollback."""
        require_keys(pairs, ("id",))
        for key in pairs:
            if key != "id":
                raise LexError("BAD_ARG")
        item_id = decode_id(pairs["id"])
        current = self.registry.get(item_id)
        if current is None:
            raise LexError("NOT_FOUND")
        self.journal.record_remove(current)
        self.registry.delete(item_id)
        return "OK REMOVE id=%s total=%d" % (item_id, self.registry.size())

    def tick(self, pairs):
        """Advance the simulated clock without touching inventory."""
        require_keys(pairs, ("n",))
        for key in pairs:
            if key != "n":
                raise LexError("BAD_ARG")
        step = decode_int(pairs["n"], 0, CLOCK_MAX)
        if self.clock + step > CLOCK_MAX:
            raise LexError("BAD_ARG")
        self.clock += step
        return "OK TICK now=%d" % self.clock

    def rollback(self, pairs):
        """Revert the trailing n journaled mutations."""
        require_keys(pairs, ("n",))
        for key in pairs:
            if key != "n":
                raise LexError("BAD_ARG")
        count = decode_int(pairs["n"], 1, CAPACITY)
        applied = self.journal.revert(self.registry, count)
        return "OK ROLLBACK n=%d total=%d" % (applied, self.registry.size())
