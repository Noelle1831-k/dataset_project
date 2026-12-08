"""Stateful security operations and mutation policies."""

from domain import KINDS, STATUSES, clone_entity, make_entity, valid_token
from lexer import parse_choice, parse_integer


class OperationEngine:
    """Apply validated commands against a registry and its undo journal."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, fields):
        """Create a new active artifact from decoded key=value fields."""
        for key in ("id", "name", "kind", "risk"):
            if key not in fields:
                return False, "ERR MISSING_FIELD"
        risk, code = parse_integer(fields["risk"], 0, 100)
        if code is not None:
            return False, "ERR " + code
        entity, code = make_entity(fields["id"], fields["name"],
                                   fields["kind"], risk,
                                   self.registry.take_seq())
        if code is not None:
            return False, "ERR " + code
        if not self.registry.add(entity):
            return False, "ERR DUPLICATE_ID"
        self.journal.record_register(entity.ident)
        return True, "OK REGISTER id=%s risk=%d status=active" % (
            entity.ident, entity.risk)

    def update(self, fields):
        """Patch one existing entity and journal its previous snapshot."""
        if "id" not in fields:
            return False, "ERR MISSING_FIELD"
        current = self.registry.get(fields["id"])
        if current is None:
            return False, "ERR NOT_FOUND"
        if len(fields) == 1:
            return False, "ERR NO_CHANGES"
        candidate = clone_entity(current)
        if "risk" in fields:
            value, code = parse_integer(fields["risk"], 0, 100)
            if code is not None:
                return False, "ERR " + code
            candidate.risk = value
        if "status" in fields:
            value, code = parse_choice(fields["status"], STATUSES)
            if code is not None:
                return False, "ERR BAD_STATUS"
            candidate.status = value
        if "name" in fields:
            if not valid_token(fields["name"], 28):
                return False, "ERR BAD_NAME"
            candidate.name = fields["name"]
        self.journal.record_mutation(current)
        self.registry.put(candidate)
        return True, "OK UPDATE id=%s risk=%d status=%s" % (
            candidate.ident, candidate.risk, candidate.status)

    def quarantine(self, fields):
        """Quarantine an entity once, refusing removed artifacts."""
        if "id" not in fields:
            return False, "ERR MISSING_FIELD"
        current = self.registry.get(fields["id"])
        if current is None:
            return False, "ERR NOT_FOUND"
        if current.status == "removed":
            return False, "ERR INVALID_STATE"
        if current.status == "quarantined":
            return False, "ERR ALREADY_QUARANTINED"
        candidate = clone_entity(current)
        self.journal.record_mutation(current)
        candidate.status = "quarantined"
        self.registry.put(candidate)
        return True, "OK QUARANTINE id=%s status=quarantined" % candidate.ident

    def rollback(self, fields):
        """Undo the requested number of successful state mutations."""
        if "count" not in fields:
            return False, "ERR MISSING_FIELD"
        count, code = parse_integer(fields["count"], 1, 1000)
        if code is not None:
            return False, "ERR " + code
        restored, code = self.journal.replay(self.registry, count)
        if code is not None:
            return False, "ERR " + code
        return True, "OK ROLLBACK restored=%d remaining=%d" % (
            restored, self.journal.size())
