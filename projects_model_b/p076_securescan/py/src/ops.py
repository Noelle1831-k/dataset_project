"""Stateful registry operations with quarantine policy enforcement."""
from domain import (Entity, new_entity, threat_index, severity,
                    valid_category, valid_status)
from lexer import parse_int, split_kv, valid_id, valid_target

MAX_SIZE = 1048576


class OperationEngine:
    """Applies REGISTER / UPDATE / REMOVE and journals each success."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, tokens):
        if len(tokens) != 6:
            return "SYNTAX", None
        scan_id, target, risk_raw, category, size_raw = tokens[1:]
        if not valid_id(scan_id):
            return "BAD_ID", None
        if not valid_target(target):
            return "BAD_TARGET", None
        risk = parse_int(risk_raw, 0, 1000)
        if risk is None:
            return "BAD_RISK", None
        if not valid_category(category):
            return "BAD_CATEGORY", None
        size_kb = parse_int(size_raw, 0, MAX_SIZE)
        if size_kb is None:
            return "BAD_SIZE", None
        if self.registry.exists(scan_id):
            return "DUP_ID", None
        entity = new_entity(scan_id, target, risk, category, size_kb)
        self.registry.add(entity)
        self.journal.record_register(scan_id)
        line = "OK REGISTER %s risk=%d threat=%d severity=%s" % (
            scan_id, risk, threat_index(risk, category), severity(risk))
        return None, line

    def update(self, tokens):
        if len(tokens) < 3:
            return "SYNTAX", None
        scan_id = tokens[1]
        if not valid_id(scan_id):
            return "BAD_ID", None
        if not self.registry.exists(scan_id):
            return "NO_ID", None
        fields = {}
        for token in tokens[2:]:
            pair = split_kv(token)
            if pair is None:
                return "BAD_ARG", None
            key, value = pair
            if key not in ("risk", "status") or key in fields:
                return "BAD_FIELD", None
            fields[key] = value
        entity = self.registry.get(scan_id)
        risk = entity.risk
        status = entity.status
        if "risk" in fields:
            risk = parse_int(fields["risk"], 0, 1000)
            if risk is None:
                return "BAD_RISK", None
        if "status" in fields:
            status = fields["status"]
            if not valid_status(status):
                return "BAD_STATUS", None
        if status == "QUARANTINED" and risk < 600:
            return "POLICY", None
        if entity.status == "CLEARED" and status != "CLEARED":
            return "POLICY", None
        prev_risk, prev_status = entity.risk, entity.status
        updated = Entity(entity.scan_id, entity.target, risk,
                         entity.category, entity.size_kb, status)
        self.registry.replace(updated)
        self.journal.record_update(scan_id, prev_risk, prev_status)
        line = "OK UPDATE %s risk=%d status=%s threat=%d" % (
            scan_id, risk, status, threat_index(risk, entity.category))
        return None, line

    def remove(self, tokens):
        if len(tokens) != 2:
            return "SYNTAX", None
        scan_id = tokens[1]
        if not valid_id(scan_id):
            return "BAD_ID", None
        entity = self.registry.remove(scan_id)
        if entity is None:
            return "NO_ID", None
        self.journal.record_remove(entity)
        return None, "OK REMOVE %s total=%d" % (scan_id, self.registry.count())

    def rollback(self, tokens):
        if len(tokens) > 2:
            return "SYNTAX", None
        count = 1 if len(tokens) == 1 else parse_int(tokens[1], 1, 100000)
        if count is None:
            return "BAD_ARG", None
        if count > self.journal.depth():
            return "RANGE", None
        restored = self.journal.rollback(count, self.registry)
        line = "ROLLBACK n=%d restored=%d remaining=%d" % (
            count, restored, self.journal.depth())
        return None, line
