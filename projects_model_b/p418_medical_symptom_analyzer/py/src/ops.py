"""Stateful mutation handlers with bounds policy and alert triggers."""
from lexer import ID_RE, NAME_RE, decode_bound, decode_fields, decode_symptoms
from domain import (
    ACUITY_MAX, ACUITY_MIN, MAX_RECORDS, WEIGHT_MAX, WEIGHT_MIN,
    build_condition, condition_band, condition_risk,
)


class OperationEngine:
    """Applies validated mutations, journalling each successful change."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, args):
        if len(args) != 5:
            return ["ERR SYNTAX"]
        cid, name, acuity_raw, weight_raw, symptom_raw = args
        if not ID_RE.match(cid) or not NAME_RE.match(name):
            return ["ERR SYNTAX"]
        acuity = decode_bound(acuity_raw, ACUITY_MIN, ACUITY_MAX)
        weight = decode_bound(weight_raw, WEIGHT_MIN, WEIGHT_MAX)
        if acuity is None or weight is None:
            return ["ERR VALUE"]
        symptoms = decode_symptoms(symptom_raw)
        if symptoms is None:
            return ["ERR SYNTAX"]
        if self.registry.get(cid) is not None:
            return ["ERR DUPLICATE"]
        if self.registry.count() >= MAX_RECORDS:
            return ["ERR LIMIT"]
        cond = build_condition(cid, name, acuity, weight, symptoms)
        self.journal.record(self.registry)
        self.registry.add(cond)
        risk = condition_risk(cond)
        lines = [
            "REGISTERED id=%s name=%s acuity=%d weight=%d syms=%d risk=%d band=%s"
            % (cid, name, acuity, weight, cond.symptom_count(), risk, condition_band(cond))
        ]
        if acuity >= 85:
            lines.append("ALERT id=%s acuity=%d risk=%d" % (cid, acuity, risk))
        return lines

    def update(self, args):
        if len(args) < 2:
            return ["ERR SYNTAX"]
        cid = args[0]
        if not ID_RE.match(cid):
            return ["ERR SYNTAX"]
        current = self.registry.get(cid)
        if current is None:
            return ["ERR NOT_FOUND"]
        fields, error = decode_fields(args[1:])
        if error is not None:
            return ["ERR " + error]
        acuity = current.acuity
        weight = current.weight
        symptoms = list(current.symptoms)
        for key, raw in fields.items():
            if key == "acuity":
                value = decode_bound(raw, ACUITY_MIN, ACUITY_MAX)
                if value is None:
                    return ["ERR VALUE"]
                acuity = value
            elif key == "weight":
                value = decode_bound(raw, WEIGHT_MIN, WEIGHT_MAX)
                if value is None:
                    return ["ERR VALUE"]
                weight = value
            else:
                decoded = decode_symptoms(raw)
                if decoded is None:
                    return ["ERR SYNTAX"]
                symptoms = decoded
        updated = build_condition(cid, current.name, acuity, weight, symptoms)
        previous_acuity = current.acuity
        self.journal.record(self.registry)
        self.registry.replace(updated)
        risk = condition_risk(updated)
        lines = [
            "UPDATED id=%s acuity=%d weight=%d syms=%d risk=%d band=%s"
            % (cid, acuity, weight, updated.symptom_count(), risk, condition_band(updated))
        ]
        if acuity >= 85 and previous_acuity < 85:
            lines.append("ALERT id=%s acuity=%d risk=%d" % (cid, acuity, risk))
        return lines

    def remove(self, args):
        if len(args) != 1:
            return ["ERR SYNTAX"]
        cid = args[0]
        if not ID_RE.match(cid):
            return ["ERR SYNTAX"]
        if self.registry.get(cid) is None:
            return ["ERR NOT_FOUND"]
        self.journal.record(self.registry)
        self.registry.remove(cid)
        return ["REMOVED id=%s count=%d" % (cid, self.registry.count())]

    def rollback(self, args):
        if len(args) != 1:
            return ["ERR SYNTAX"]
        steps = decode_bound(args[0], 1, 1000)
        if steps is None:
            return ["ERR VALUE"]
        if self.journal.depth() == 0:
            return ["ERR EMPTY"]
        applied = self.journal.rollback(self.registry, steps)
        return [
            "ROLLBACK applied=%d count=%d seq=%d"
            % (applied, steps, self.journal.depth())
        ]
