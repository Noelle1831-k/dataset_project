"""Threat entities, controlled vocabularies, and security policy helpers."""

from dataclasses import dataclass

KINDS = ("FILE", "APP", "PROCESS")
VERDICTS = ("CLEAN", "SUSPECT", "MALWARE", "RANSOMWARE")
BANDS = ("LOW", "GUARDED", "HIGH", "CRITICAL")
ACTIONS = {
    "CLEAN": "ALLOW",
    "SUSPECT": "REVIEW",
    "MALWARE": "QUARANTINE",
    "RANSOMWARE": "BLOCK",
}


@dataclass
class ThreatRecord:
    """A registered inspected artifact."""

    id: str
    name: str
    kind: str
    score: int
    verdict: str


def normalize_enum(raw, allowed, code):
    """Uppercase and validate one vocabulary token."""
    value = raw.upper()
    if value not in allowed:
        raise ValueError(code)
    return value


def valid_id(value):
    """Identifiers are compact ASCII words."""
    return 1 <= len(value) <= 32 and all(ch.isalnum() or ch in "_-" for ch in value)


def valid_name(value):
    """Names accept common filename punctuation but never whitespace."""
    return 1 <= len(value) <= 40 and all(ch.isalnum() or ch in "._-/" for ch in value)


def risk_band(score):
    """Map an exact basis-point score to a fixed severity band."""
    if score >= 8000:
        return "CRITICAL"
    if score >= 5000:
        return "HIGH"
    if score >= 2000:
        return "GUARDED"
    return "LOW"


def action_for(verdict):
    """Return the deterministic mitigation recommendation."""
    return ACTIONS[verdict]


def is_alert(record):
    """Malware verdicts and critical scores enter the alert counter."""
    return record.verdict in ("MALWARE", "RANSOMWARE") or record.score >= 8000


def build_record(record_id, name, kind, score, verdict):
    """Validate fields and construct one immutable-identity record."""
    if not valid_id(record_id):
        raise ValueError("ID")
    if not valid_name(name):
        raise ValueError("NAME")
    if kind not in KINDS:
        raise ValueError("KIND")
    if score < 0 or score > 10000:
        raise ValueError("SCORE")
    if verdict not in VERDICTS:
        raise ValueError("VERDICT")
    return ThreatRecord(record_id, name, kind, score, verdict)


def copy_record(record):
    """Clone a record for journal snapshots."""
    return ThreatRecord(record.id, record.name, record.kind, record.score, record.verdict)
