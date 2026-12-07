"""Stateful medical-study mutations and policy checks."""

from domain import (
    LESION_TYPES, MAX_LESIONS, MODALITIES, REGIONS, Lesion,
    alerts_for, grade_for, make_study, study_score,
)
from lexer import decode_id, decode_uint, only_keys


class OperationEngine:
    """Applies validated mutations and records pre-change snapshots."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def _value(self, fields, key, allowed):
        value = fields.get(key)
        return value if value in allowed else None

    def register(self, fields):
        if not only_keys(fields, ("id", "modality", "region", "quality")):
            return ["ERR SYNTAX"]
        ident = decode_id(fields["id"])
        modality = self._value(fields, "modality", MODALITIES)
        region = self._value(fields, "region", REGIONS)
        quality = decode_uint(fields["quality"])
        if ident is None or modality is None or region is None or quality is None:
            return ["ERR ARG"]
        if quality > 100:
            return ["ERR RANGE"]
        if self.registry.has(ident):
            return ["ERR DUPLICATE"]
        self.journal.record(self.registry)
        self.registry.add(make_study(ident, modality, region, quality))
        return [f"OK REGISTER id={ident}"]

    def find(self, fields):
        if not only_keys(fields, ("id", "type", "size", "confidence")):
            return ["ERR SYNTAX"]
        ident = decode_id(fields["id"])
        kind = self._value(fields, "type", LESION_TYPES)
        size = decode_uint(fields["size"])
        confidence = decode_uint(fields["confidence"])
        if ident is None or kind is None or size is None or confidence is None:
            return ["ERR ARG"]
        if size < 1 or size > 200 or confidence > 10000:
            return ["ERR RANGE"]
        study = self.registry.get(ident)
        if study is None:
            return ["ERR NOT_FOUND"]
        if len(study.lesions) >= MAX_LESIONS:
            return ["ERR LIMIT"]
        self.journal.record(self.registry)
        study.lesions.append(Lesion(kind, size, confidence))
        study.analyzed = False
        score = study_score(study)
        return [f"OK FIND id={ident} lesions={len(study.lesions)} score={score} grade={grade_for(score)}"]

    def analyze(self, fields):
        if not only_keys(fields, ("id",)):
            return ["ERR SYNTAX"]
        ident = decode_id(fields["id"])
        if ident is None:
            return ["ERR ARG"]
        study = self.registry.get(ident)
        if study is None:
            return ["ERR NOT_FOUND"]
        self.journal.record(self.registry)
        study.analyzed = True
        score = study_score(study)
        line = (f"OK ANALYZE id={ident} lesions={len(study.lesions)} "
                f"score={score} grade={grade_for(score)} alerts={alerts_for(study)}")
        return [line]

    def remove(self, fields):
        if not only_keys(fields, ("id",)):
            return ["ERR SYNTAX"]
        ident = decode_id(fields["id"])
        if ident is None:
            return ["ERR ARG"]
        if not self.registry.has(ident):
            return ["ERR NOT_FOUND"]
        self.journal.record(self.registry)
        self.registry.remove(ident)
        return [f"OK REMOVE id={ident} remaining={self.registry.count()}"]
