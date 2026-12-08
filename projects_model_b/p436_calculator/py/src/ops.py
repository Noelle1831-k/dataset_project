"""Stateful calculation operations: register, update, remove, rollback."""
from __future__ import annotations

import domain
import lexer
from journal import JournalLog
from registry import Registry


class OperationEngine:
    """Mutating half of the engine, backed by a registry and a journal."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()

    def register(self, tokens):
        """Create one CALC record from a validated command tail."""
        if len(tokens) < 4:
            return ["ERR SYNTAX"]
        name = tokens[1]
        kind = tokens[2]
        if not lexer.valid_name(name):
            return ["ERR BAD_NAME"]
        if not lexer.valid_kind(kind, domain.KINDS):
            return ["ERR BAD_KIND"]
        if self.registry.find(name) is not None:
            return ["ERR DUP_NAME"]
        value = None
        if kind == "CONV":
            if len(tokens) != 5 or not tokens[4].startswith("unit="):
                return ["ERR SYNTAX"]
            ok, amount = lexer.parse_int(tokens[3], domain.VALUE_LIMIT)
            if not ok:
                return ["ERR BAD_VALUE"]
            value = domain.calc_unit(amount, tokens[4][5:])
            if value is None:
                return ["ERR BAD_UNIT"]
        elif len(tokens) != 4:
            return ["ERR SYNTAX"]
        elif kind == "SCI":
            value = self._decode_sci(tokens[3])
            if value is None:
                return ["ERR BAD_SCI"]
        elif kind == "PCT":
            ok, basis = lexer.parse_uint(tokens[3], domain.BP_LIMIT)
            if not ok:
                return ["ERR BAD_RANGE"]
            value = domain.calc_pct(basis)
        else:
            ok, value = lexer.parse_int(tokens[3], domain.VALUE_LIMIT)
            if not ok:
                return ["ERR BAD_VALUE"]
        record = self.registry.insert(domain.Record(self.registry.allocate(), name, kind, value))
        self.journal.record(record.rid, None)
        return ["OK REGISTER %d %s %s %d" % (record.rid, record.name, record.kind, record.value)]

    def update(self, tokens):
        """Apply one field mutation under archive and duplicate-name policy."""
        if len(tokens) != 4:
            return ["ERR SYNTAX"]
        ok, rid = lexer.parse_uint(tokens[1], 10 ** 9)
        if not ok:
            return ["ERR BAD_ARG"]
        record = self.registry.get(rid)
        if record is None:
            return ["ERR NOT_FOUND"]
        if record.status == domain.STATUS_ARCHIVED:
            return ["ERR ALREADY_ARCHIVED"]
        field = tokens[2]
        if field not in domain.FIELDS:
            return ["ERR BAD_FIELD"]
        token = tokens[3]
        if field == "name":
            if not lexer.valid_name(token):
                return ["ERR BAD_NAME"]
            if self.registry.find(token) is not None:
                return ["ERR DUP_NAME"]
        elif field == "kind" and not lexer.valid_kind(token, domain.KINDS):
            return ["ERR BAD_KIND"]
        elif field == "status" and token not in domain.STATUSES:
            return ["ERR BAD_ARG"]
        elif field == "value":
            if ":" in token:
                token = self._decode_sci(token)
                if token is None:
                    return ["ERR BAD_VALUE"]
            else:
                parsed, token = lexer.parse_int(token, domain.VALUE_LIMIT)
                if not parsed:
                    return ["ERR BAD_VALUE"]
        image = domain.snapshot(record)
        self._apply(record, field, token)
        self.journal.record(record.rid, image)
        return ["OK UPDATE %d %s %s %d" % (record.rid, field, token, record.ops)]

    def remove(self, tokens):
        """Archive a live record; archiving twice is a domain error."""
        if len(tokens) != 2:
            return ["ERR SYNTAX"]
        ok, rid = lexer.parse_uint(tokens[1], 10 ** 9)
        if not ok:
            return ["ERR BAD_ARG"]
        record = self.registry.get(rid)
        if record is None:
            return ["ERR NOT_FOUND"]
        if record.status == domain.STATUS_ARCHIVED:
            return ["ERR ALREADY_ARCHIVED"]
        image = domain.snapshot(record)
        record.status = domain.STATUS_ARCHIVED
        domain.touch(record)
        self.journal.record(rid, image)
        return ["OK REMOVE %d %s" % (rid, record.name)]

    def rollback(self, tokens):
        """Replay the last n before-images, newest first."""
        if len(tokens) != 2:
            return ["ERR SYNTAX"]
        ok, count = lexer.parse_uint(tokens[1], 64)
        if not ok or count < 1:
            return ["ERR BAD_ARG"]
        if self.journal.depth() < count:
            return ["ERR NO_HISTORY"]
        for rid, image in self.journal.pop(count):
            if image is None:
                self.registry.drop(rid)
            else:
                self.registry.insert(domain.restore(image))
        return ["OK ROLLBACK %d %d" % (count, self.journal.depth())]

    def _apply(self, record, field, token):
        """Write one validated field value onto a record."""
        if field == "name":
            self.registry.rename(record, token)
        elif field == "kind":
            record.kind = token
        elif field == "status":
            record.status = token
        else:
            record.value = token
        domain.touch(record)

    def _decode_sci(self, token):
        """Decode a mantissa:exponent compound token into micro-units."""
        pair = lexer.split_pair(token)
        if pair is None:
            return None
        ok_m, mantissa = lexer.parse_int(pair[0], domain.MANTISSA_LIMIT)
        ok_e, exponent = lexer.parse_int(pair[1], 99)
        if not ok_m or not ok_e:
            return None
        return domain.calc_sci(mantissa, exponent)
