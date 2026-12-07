"""Stateful mutation engine enforcing registration and update policy."""

from domain import (FIELDS, FIELD_BOUNDS, LANGS, build_record, classify,
                    efficiency)
from lexer import TokenError, decode_int, require, require_choice


class OperationEngine:
    """Applies REGISTER / UPDATE / REMOVE / ROLLBACK against shared state."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def _reject_extra(self, fields, allowed):
        """Reject unexpected keys so payloads stay canonical."""
        for key in fields:
            if key not in allowed:
                raise TokenError("BAD_ARG")

    def register(self, fields):
        """Create a record, journal the insertion and echo the derived score."""
        self._reject_extra(fields, ("id", "lang", "time", "space", "loops", "depth"))
        rid = decode_int(require(fields, "id"), 1, 99_999)
        lang = require_choice(fields, "lang", LANGS)
        time = decode_int(require(fields, "time"), 1, 2_000_000_000)
        space = decode_int(require(fields, "space"), 0, 1_000_000_000)
        loops = decode_int(require(fields, "loops"), 0, 12)
        depth = decode_int(require(fields, "depth"), 0, 32)
        if self.registry.contains(rid):
            raise TokenError("DUPLICATE")
        record = build_record(rid, lang, time, space, loops, depth,
                              self.registry.next_seq())
        self.registry.add(record)
        self.journal.push("REGISTER", rid, None, record)
        self.registry.mutations += 1
        return ["OK REGISTER %d eff=%d class=%s seq=%d"
                % (rid, efficiency(record), classify(record.time), record.seq)]

    def update(self, fields):
        """Mutate one numeric field, snapshotting the previous value."""
        self._reject_extra(fields, ("id", "field", "value"))
        rid = decode_int(require(fields, "id"), 1, 99_999)
        name = require(fields, "field").lower()
        if name not in FIELDS:
            raise TokenError("IMMUTABLE")
        record = self.registry.get(rid)
        if record is None:
            raise TokenError("NOT_FOUND")
        low, high = FIELD_BOUNDS[name]
        value = decode_int(require(fields, "value"), low, high)
        before = record.clone()
        setattr(record, name, value)
        self.journal.push("UPDATE", rid, before, record)
        self.registry.mutations += 1
        return ["OK UPDATE %d %s=%d eff=%d" % (rid, name, value, efficiency(record))]

    def remove(self, fields):
        """Delete a record while keeping the pre-image for rollback."""
        self._reject_extra(fields, ("id",))
        rid = decode_int(require(fields, "id"), 1, 99_999)
        record = self.registry.get(rid)
        if record is None:
            raise TokenError("NOT_FOUND")
        before = record.clone()
        self.registry.remove(rid)
        self.journal.push("REMOVE", rid, before, None)
        self.registry.mutations += 1
        return ["OK REMOVE %d" % rid]

    def rollback(self, fields):
        """Replay the journal backwards for the requested depth."""
        self._reject_extra(fields, ("n",))
        limit = decode_int(require(fields, "n"), 1, 1_000)
        if self.journal.depth() == 0:
            raise TokenError("JOURNAL_EMPTY")
        undone = self.journal.rollback(self.registry, limit)
        return ["OK ROLLBACK undone=%d size=%d" % (undone, self.journal.depth())]
