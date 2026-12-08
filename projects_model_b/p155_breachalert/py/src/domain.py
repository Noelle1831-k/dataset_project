"""Breach domain entities, status constants, scoring, and invariants."""
from dataclasses import dataclass

CATEGORIES = ("AUTH", "NETWORK", "DATA", "MALWARE", "PRIVILEGE")
STATUS_OPEN = "OPEN"
STATUS_TRIAGED = "TRIAGED"
STATUS_RESOLVED = "RESOLVED"
STATUS_SUPPRESSED = "SUPPRESSED"
STATUSES = (STATUS_OPEN, STATUS_TRIAGED, STATUS_RESOLVED, STATUS_SUPPRESSED)

TRANSITIONS = {
    STATUS_OPEN: (STATUS_OPEN, STATUS_TRIAGED, STATUS_SUPPRESSED),
    STATUS_TRIAGED: (STATUS_TRIAGED, STATUS_RESOLVED, STATUS_SUPPRESSED),
    STATUS_RESOLVED: (STATUS_RESOLVED,),
    STATUS_SUPPRESSED: (STATUS_SUPPRESSED,),
}


@dataclass
class Finding:
    """One immutable-identity security finding tracked by the engine."""
    ident: str
    asset: str
    category: str
    severity: int
    confidence: int
    status: str
    score: int
    alert: int
    seq: int

    def copy(self):
        """Clone the finding for snapshot isolation."""
        return Finding(self.ident, self.asset, self.category, self.severity,
                       self.confidence, self.status, self.score,
                       self.alert, self.seq)


def compute_score(severity, confidence):
    """Compute the exact integer risk score without floating point."""
    return severity * 1000 + confidence // 20


def alert_active(severity, confidence):
    """High-severity, high-confidence findings raise an active alert."""
    return int(severity >= 4 and confidence >= 8000)


def valid_category(category):
    return category in CATEGORIES


def valid_status(status):
    return status in STATUSES


def valid_transition(old_status, new_status):
    """Policy table for lifecycle movement, including idempotent moves."""
    return new_status in TRANSITIONS.get(old_status, ())


def build_finding(ident, asset, category, severity, confidence, seq):
    """Build a fresh OPEN finding and derive score and alert state."""
    score = compute_score(severity, confidence)
    return Finding(ident, asset, category, severity, confidence,
                   STATUS_OPEN, score, alert_active(severity, confidence), seq)
