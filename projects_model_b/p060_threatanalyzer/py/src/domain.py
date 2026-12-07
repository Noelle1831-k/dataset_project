"""Threat entities, enums and invariant-preserving mutations."""
from dataclasses import dataclass, replace
from lexer import LexError, parse_id, parse_int

SOURCES = ("net", "log", "user", "host")
CATEGORIES = ("malware", "phish", "intrusion", "anomaly", "exfil")
STATUSES = ("open", "triage", "closed")
ALERT_RISK = 900

@dataclass
class Threat:
    id: str
    severity: int
    confidence: int
    source: str
    category: str
    status: str = "open"

    def risk(self):
        return self.severity * 100 + self.confidence

def check_enum(value, allowed, code="value"):
    if value not in allowed:
        raise LexError(code)
    return value

def copy_threat(threat):
    return replace(threat)

def make_threat(fields):
    needed = ("id", "severity", "confidence", "source", "category")
    if any(key not in fields for key in needed):
        raise LexError("arg")
    threat = Threat(parse_id(fields["id"]), parse_int(fields["severity"], 1, 10),
                    parse_int(fields["confidence"], 0, 100),
                    check_enum(fields["source"], SOURCES),
                    check_enum(fields["category"], CATEGORIES),
                    check_enum(fields.get("status", "open"), STATUSES))
    return threat

def apply_field(threat, key, value):
    if key == "severity":
        threat.severity = parse_int(value, 1, 10)
    elif key == "confidence":
        threat.confidence = parse_int(value, 0, 100)
    elif key == "status":
        threat.status = check_enum(value, STATUSES)
    elif key == "source":
        threat.source = check_enum(value, SOURCES)
    elif key == "category":
        threat.category = check_enum(value, CATEGORIES)
    else:
        raise LexError("syntax")
