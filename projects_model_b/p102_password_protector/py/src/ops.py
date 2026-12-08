"""Stateful vault operations, policy checks, and rollback wiring."""

from domain import (DomainError, build_record, policy_ok, valid_label, MAX_AGE,
                    MAX_LENGTH)
from lexer import ParseError, int_field, require_keys


class OperationEngine:
    """Dispatch mutating commands against a registry and journal."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def handle_register(self, tokens):
        require_keys(tokens, ("id", "service", "upper", "lower", "digits",
                              "symbols", "age"))
        ident = tokens["id"]
        service = tokens["service"]
        if not valid_label(ident, 32) or not valid_label(service, 24):
            raise ParseError("ARG")
        if self.registry.has_active(ident):
            raise ParseError("EXISTS")
        upper = int_field(tokens, "upper", 0, MAX_LENGTH)
        lower = int_field(tokens, "lower", 0, MAX_LENGTH)
        digits = int_field(tokens, "digits", 0, MAX_LENGTH)
        symbols = int_field(tokens, "symbols", 0, MAX_LENGTH)
        age = int_field(tokens, "age", 0, MAX_AGE)
        record = build_record(ident, service, upper, lower, digits, symbols, age)
        self.journal.capture("REGISTER", ident, self.registry.get_any(ident))
        self.registry.put(record)
        verdict = "OK" if policy_ok(record) else "FAIL"
        return ["OK REGISTER id=%s score=%d status=%s version=1 policy=%s"
                % (ident, record.score, record.status, verdict)]

    def handle_update(self, tokens):
        optional = ("service", "upper", "lower", "digits", "symbols", "age")
        require_keys(tokens, ("id",), optional)
        ident = tokens["id"]
        if not valid_label(ident, 32):
            raise ParseError("ARG")
        if not any(key in tokens for key in optional):
            raise ParseError("ARG")
        old = self.registry.get_active(ident)
        service = tokens.get("service", old.service)
        if not valid_label(service, 24):
            raise ParseError("ARG")
        upper = int_field(tokens, "upper", 0, MAX_LENGTH) if "upper" in tokens else old.upper
        lower = int_field(tokens, "lower", 0, MAX_LENGTH) if "lower" in tokens else old.lower
        digits = int_field(tokens, "digits", 0, MAX_LENGTH) if "digits" in tokens else old.digits
        symbols = int_field(tokens, "symbols", 0, MAX_LENGTH) if "symbols" in tokens else old.symbols
        age = int_field(tokens, "age", 0, MAX_AGE) if "age" in tokens else old.age
        record = build_record(ident, service, upper, lower, digits, symbols,
                              age, old.version + 1)
        self.journal.capture("UPDATE", ident, old)
        self.registry.put(record)
        verdict = "OK" if policy_ok(record) else "FAIL"
        return ["OK UPDATE id=%s score=%d status=%s version=%d policy=%s"
                % (ident, record.score, record.status, record.version, verdict)]

    def handle_remove(self, tokens):
        require_keys(tokens, ("id",))
        ident = tokens["id"]
        if not valid_label(ident, 32):
            raise ParseError("ARG")
        old = self.registry.get_active(ident)
        self.journal.capture("REMOVE", ident, old)
        archived = old.clone()
        archived.active = False
        self.registry.put(archived)
        return ["OK REMOVE id=%s" % ident]

    def handle_rollback(self, tokens):
        require_keys(tokens, ("n",))
        steps = int_field(tokens, "n", 1, 10000)
        if self.journal.size() < steps:
            raise DomainError("EMPTY")
        done = self.journal.rollback(self.registry, steps)
        return ["OK ROLLBACK steps=%d" % done]
