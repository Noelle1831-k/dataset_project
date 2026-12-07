"""Threat entity invariants and deterministic score semantics."""
from dataclasses import dataclass, replace
from lexer import LexError, parse_id, parse_int, parse_status, parse_word

MIN_SEVERITY = 1
MAX_SEVERITY = 5
MIN_CONFIDENCE = 0
MAX_CONFIDENCE = 10000
ALERT_THRESHOLD = 12000
STATUSES = ("OPEN", "MITIGATED", "IGNORED")


@dataclass
class Threat:
    """An immutable security finding; updates create a new value."""
    ident: str
    category: str
    severity: int
    confidence: int
    source: str
    status: str = "OPEN"

    @property
    def score(self):
        """Integer threat score in the fixed 0..15000 range."""
        return self.severity * 2000 + self.confidence // 2

    @property
    def alert(self):
        """Whether the score crosses the alert threshold."""
        return self.score >= ALERT_THRESHOLD

    def with_update(self, field, value):
        """Return a copy with exactly one validated policy field changed."""
        if field == "category":
            return replace(self, category=parse_word(value).upper())
        if field == "source":
            return replace(self, source=parse_word(value).lower())
        if field == "status":
            return replace(self, status=parse_status(value))
        if field == "severity":
            return replace(self, severity=parse_int(value, MIN_SEVERITY, MAX_SEVERITY))
        if field == "confidence":
            return replace(self, confidence=parse_int(value, MIN_CONFIDENCE, MAX_CONFIDENCE))
        raise LexError("VALUE")


def build_threat(args):
    """Validate a REGISTER argument map and construct its threat."""
    ident = parse_id(args["id"])
    category = parse_word(args["category"]).upper()
    severity = parse_int(args["severity"], MIN_SEVERITY, MAX_SEVERITY)
    confidence = parse_int(args["confidence"], MIN_CONFIDENCE, MAX_CONFIDENCE)
    source = parse_word(args["source"]).lower()
    status = parse_status(args.get("status", "OPEN"))
    return Threat(ident, category, severity, confidence, source, status)


def canonical_row(threat):
    """Serialize the stable fields shared by filter and inspect output."""
    return ("id={} category={} severity={} confidence={} source={} status={} score={} alert={}"
            .format(threat.ident, threat.category, threat.severity, threat.confidence,
                    threat.source, threat.status, threat.score, 1 if threat.alert else 0))
