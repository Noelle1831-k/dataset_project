"""Mutation journal with inverse patches, bounded depth and rollback replay."""

from lexer import LexError, decode_int, parse_pairs, require

JOURNAL_LIMIT = 2048
ROLLBACK_MAX = 100


class Journal:
    """Append-only log of inverse patches over a shared Registry."""

    def __init__(self, registry, limit=JOURNAL_LIMIT):
        self.registry = registry
        self.limit = limit
        self.entries = []

    def depth(self):
        """Number of replayable mutations."""
        return len(self.entries)

    def _push(self, entry):
        if len(self.entries) >= self.limit:
            self.entries.pop(0)
        self.entries.append(entry)

    def record_insert(self, oid):
        """An insert is undone by deleting the identifier again."""
        self._push(("ADD", oid, None))

    def record_patch(self, before):
        """A patch is undone by restoring the pre-mutation snapshot."""
        self._push(("MOD", before.oid, before))

    def record_delete(self, before):
        """A delete is undone by re-inserting the removed snapshot."""
        self._push(("DEL", before.oid, before))

    def _replay(self, entry):
        kind, oid, before = entry
        if kind == "ADD":
            if self.registry.get(oid) is not None:
                self.registry.drop(oid)
        elif kind == "MOD":
            if before is not None:
                self.registry.replace(before)
        elif kind == "DEL":
            if before is not None and self.registry.get(oid) is None:
                self.registry.insert(before)

    def rollback(self, tokens):
        """Undo the last k journaled mutations in reverse order."""
        pairs = require(parse_pairs(tokens, ("n",)), ("n",))
        steps = decode_int(pairs["n"], 1, ROLLBACK_MAX)
        if steps > len(self.entries):
            raise LexError("ROLLBACK")
        reverted = 0
        for _ in range(steps):
            self._replay(self.entries.pop())
            reverted += 1
        return ["OK ROLLBACK reverted=%d count=%d"
                % (reverted, self.registry.size())]
