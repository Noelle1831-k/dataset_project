"""Stateful class-registry operations and policy enforcement."""

from domain import MAX_COST, MAX_POWER, MAX_SYNERGY, MIN_COST, build_entry, is_role
from lexer import decode_int, token_count, valid_id


class OperationEngine:
    """Applies validated mutations while preserving journal history."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, tokens):
        """Register a new class or explain why it was rejected."""
        if not token_count(tokens, 6):
            return ["ERR SYNTAX"]
        identifier, role = tokens[1], tokens[2]
        if not valid_id(identifier) or not is_role(role):
            return ["ERR BAD_ARG"]
        power = decode_int(tokens[3], 0, MAX_POWER)
        synergy = decode_int(tokens[4], 0, MAX_SYNERGY)
        cost = decode_int(tokens[5], MIN_COST, MAX_COST)
        if power is None or synergy is None or cost is None:
            return ["ERR BAD_ARG"]
        if self.registry.get(identifier) is not None:
            return ["ERR DUP_ID"]
        self.journal.record(self.registry, "register " + identifier)
        self.registry.add(build_entry(identifier, role, power, synergy, cost))
        return ["OK REGISTER " + identifier]

    def update(self, tokens):
        """Update one domain field of an existing class."""
        if not token_count(tokens, 4):
            return ["ERR SYNTAX"]
        identifier, field, raw_value = tokens[1], tokens[2].lower(), tokens[3]
        if not valid_id(identifier):
            return ["ERR BAD_ARG"]
        if field not in ("role", "power", "synergy", "cost"):
            return ["ERR SYNTAX"]
        entry = self.registry.get(identifier)
        if entry is None:
            return ["ERR NOT_FOUND"]
        if field == "role":
            if not is_role(raw_value):
                return ["ERR BAD_ARG"]
            value = raw_value
        elif field == "power":
            value = decode_int(raw_value, 0, MAX_POWER)
        elif field == "synergy":
            value = decode_int(raw_value, 0, MAX_SYNERGY)
        else:
            value = decode_int(raw_value, MIN_COST, MAX_COST)
        if value is None:
            return ["ERR BAD_ARG"]
        self.journal.record(self.registry, "update " + identifier)
        updated = build_entry(entry.id, entry.role, entry.power, entry.synergy, entry.cost)
        setattr(updated, field, value)
        self.registry.replace(updated)
        return ["OK UPDATE %s %s %s" % (identifier, field, value)]

    def remove(self, tokens):
        """Remove an existing class."""
        if not token_count(tokens, 2):
            return ["ERR SYNTAX"]
        identifier = tokens[1]
        if not valid_id(identifier):
            return ["ERR BAD_ARG"]
        if self.registry.get(identifier) is None:
            return ["ERR NOT_FOUND"]
        self.journal.record(self.registry, "remove " + identifier)
        self.registry.remove(identifier)
        return ["OK REMOVE " + identifier]

    def rollback(self, tokens):
        """Replay journal snapshots backwards by the requested amount."""
        if not token_count(tokens, 2):
            return ["ERR SYNTAX"]
        amount = decode_int(tokens[1], 1, 1000000)
        if amount is None:
            return ["ERR BAD_ARG"]
        if self.journal.depth() == 0:
            return ["ERR EMPTY_JOURNAL"]
        applied = self.journal.rollback(self.registry, amount)
        return ["OK ROLLBACK %d" % applied]
