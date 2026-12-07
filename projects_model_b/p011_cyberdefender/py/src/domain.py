"""Threat entities, risk arithmetic and status policy."""
STATUSES = ("OPEN", "MITIGATED", "IGNORED")

class Threat:
    """Immutable-by-convention threat record."""
    def __init__(self, tid: str, severity: int, confidence: int, source: str) -> None:
        self.id = tid
        self.severity = severity
        self.confidence = confidence
        self.source = source
        self.status = "OPEN"
        self.revision = 0

    def risk(self) -> int:
        """Return the exact integer risk score."""
        return self.severity * 10000 + self.confidence

    def copy(self) -> "Threat":
        """Clone the record before a mutation."""
        other = Threat(self.id, self.severity, self.confidence, self.source)
        other.status = self.status
        other.revision = self.revision
        return other

    def render(self) -> str:
        """Render canonical record fields."""
        return ("id=%s severity=%d confidence=%d status=%s source=%s risk=%d revision=%d"
                % (self.id, self.severity, self.confidence, self.status,
                   self.source, self.risk(), self.revision))

def make_threat(tid: str, severity: int, confidence: int, source: str) -> Threat:
    """Build a validated new threat in OPEN state."""
    if severity < 1 or severity > 5 or confidence < 0 or confidence > 10000:
        raise ValueError("range")
    return Threat(tid, severity, confidence, source)

def parse_status(token: str) -> str:
    """Normalize a status token."""
    value = token.upper()
    if value not in STATUSES:
        raise ValueError("status")
    return value

def transition_allowed(old: str, new: str) -> bool:
    """Apply the explicit status transition table."""
    if old == new:
        return True
    if old == "OPEN":
        return new in ("MITIGATED", "IGNORED")
    if old in ("MITIGATED", "IGNORED"):
        return new == "OPEN"
    return False

def should_alert(threat: Threat) -> bool:
    """Critical-alert trigger: open, severe and high confidence."""
    return (threat.status == "OPEN" and threat.severity >= 4
            and threat.confidence >= 8500)

def alert_line(threat: Threat) -> str:
    """Canonical alert emitted by mutating commands."""
    return "ALERT CRITICAL id=%s severity=%d confidence=%d risk=%d" % (
        threat.id, threat.severity, threat.confidence, threat.risk())
