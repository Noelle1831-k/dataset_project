"""Stateful command policy and domain operations."""

import domain
import lexer
import metrics
import search
from journal import JournalLog
from registry import Counters, Repository

METRIC_KEYS = tuple(domain.RANGE)


class OperationEngine:
    def __init__(self):
        self.repository = Repository()
        self.journal = JournalLog()
        self.counters = Counters()

    def execute(self, command, fields):
        """Run one parsed command and return output lines."""
        if command == "REGISTER":
            return self._register(fields)
        if command == "UPDATE":
            return self._update(fields)
        if command == "REMOVE":
            return self._remove(fields)
        if command == "ROLLBACK":
            return self._rollback(fields)
        if command == "INSPECT":
            return self._inspect(fields)
        if command == "LEADERBOARD":
            return self._leaderboard(fields)
        if command == "REPORT":
            return self._report(fields)
        return ["ERR UNKNOWN"]

    def _register(self, fields):
        err = lexer.reject_extra(fields, ("id",) + METRIC_KEYS)
        if err:
            return ["ERR " + err]
        if "id" not in fields or not lexer.is_identifier(fields["id"]):
            return ["ERR ARG"]
        values = {}
        for key in METRIC_KEYS:
            if key not in fields:
                return ["ERR ARG"]
            low, high = domain.RANGE[key]
            value, err = lexer.parse_int(fields[key], low, high)
            if err:
                return ["ERR " + err]
            values[key] = value
        record = domain.Record(fields["id"], values["cyclomatic"], values["nesting"],
                               values["duplication"], values["loc"])
        if not self.repository.insert(record):
            return ["ERR DUPLICATE"]
        self.journal.record("REGISTER", None, record)
        self.counters.note("REGISTER")
        return ["OK REGISTER id=%s score=%d risk=%s" % (record.ident, record.score(), record.risk())]

    def _update(self, fields):
        err = lexer.reject_extra(fields, ("id",) + METRIC_KEYS)
        if err or "id" not in fields:
            return ["ERR " + (err or "ARG")]
        record = self.repository.find(fields["id"])
        if record is None:
            return ["ERR NOT_FOUND"]
        updates = {}
        for key in METRIC_KEYS:
            if key not in fields:
                continue
            low, high = domain.RANGE[key]
            value, err = lexer.parse_int(fields[key], low, high)
            if err:
                return ["ERR " + err]
            updates[key] = value
        if not updates:
            return ["ERR ARG"]
        revised = domain.revise(record, updates)
        self.repository.put(revised)
        self.journal.record("UPDATE", record, revised)
        self.counters.note("UPDATE")
        return ["OK UPDATE id=%s score=%d risk=%s revisions=%d"
                % (revised.ident, revised.score(), revised.risk(), revised.revisions)]

    def _remove(self, fields):
        err = lexer.reject_extra(fields, ("id",))
        if err or "id" not in fields:
            return ["ERR " + (err or "ARG")]
        record = self.repository.find(fields["id"])
        if record is None:
            return ["ERR NOT_FOUND"]
        self.repository.discard(record.ident)
        self.journal.record("REMOVE", record, None)
        self.counters.note("REMOVE")
        return ["OK REMOVE id=" + record.ident]

    def _rollback(self, fields):
        err = lexer.reject_extra(fields, ("steps",))
        if err:
            return ["ERR " + err]
        steps = 1
        if "steps" in fields:
            steps, err = lexer.parse_int(fields["steps"], 1, 100)
            if err:
                return ["ERR " + err]
        err, applied = self.journal.rollback(self.repository, steps)
        if err:
            return ["ERR " + err]
        return ["OK ROLLBACK steps=%d applied=%d" % (steps, applied)]

    def _inspect(self, fields):
        err = lexer.reject_extra(fields, ("id",))
        if err or "id" not in fields:
            return ["ERR " + (err or "ARG")]
        record = self.repository.find(fields["id"])
        if record is None:
            return ["ERR NOT_FOUND"]
        return [metrics.format_inspection(record)]

    def _leaderboard(self, fields):
        err = lexer.reject_extra(fields, ("top", "risk", "min", "max"))
        if err:
            return ["ERR " + err]
        top = 5
        if "top" in fields:
            top, err = lexer.parse_int(fields["top"], 1, 100)
            if err:
                return ["ERR " + err]
        risk = fields.get("risk")
        if risk is not None and risk not in domain.RISK_ORDER:
            return ["ERR ARG"]
        limits = {}
        for key, low, high in (("min", 0, 200000), ("max", 0, 200000)):
            if key in fields:
                limits[key], err = lexer.parse_int(fields[key], low, high)
                if err:
                    return ["ERR " + err]
        selected = search.select_records(self.repository.values(), top, risk,
                                         limits.get("min"), limits.get("max"))
        if not selected:
            return ["ERR EMPTY"]
        return [metrics.format_rank(index + 1, item)
                for index, item in enumerate(selected)]

    def _report(self, fields):
        if fields:
            return ["ERR ARG"]
        items = self.repository.values()
        if not items:
            return ["ERR EMPTY"]
        return [metrics.format_report(items)]
