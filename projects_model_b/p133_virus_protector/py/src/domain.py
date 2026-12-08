"""Domain entities, security policy constants and invariant checks."""
from dataclasses import dataclass

ACTIVE = "ACTIVE"
QUARANTINED = "QUARANTINED"
MAX_RISK = 10000
AUTO_QUARANTINE = 8500
ALERT_RISK = 9000
RELEASE_LIMIT = 7000
HIGH_RISK = 8000


@dataclass
class Threat:
    """A protected artifact plus its accumulated exposure measurements."""
    id: str
    zone: str
    risk: int
    threats: int = 0
    scans: int = 0
    quarantined: bool = False

    @property
    def status(self):
        """Project the boolean isolation state into a protocol token."""
        return QUARANTINED if self.quarantined else ACTIVE

    def clone(self):
        """Copy all mutable fields for journal snapshot isolation."""
        return Threat(self.id, self.zone, self.risk, self.threats,
                      self.scans, self.quarantined)


def make_threat(ident, zone, risk):
    """Build a fresh monitored artifact after caller-side validation."""
    return Threat(ident, zone, risk)


def state_valid(item):
    """Defensive invariant used before every snapshot is committed."""
    return (0 <= item.risk <= MAX_RISK and item.threats >= 0
            and item.scans >= 0 and valid_status(item.status))


def valid_status(value):
    """Accept only the two canonical externally visible states."""
    return value in (ACTIVE, QUARANTINED)


def should_quarantine(risk):
    """Exact inclusive threshold used by scan-driven policy."""
    return risk >= AUTO_QUARANTINE


def is_alert(risk):
    """Separate alert threshold keeps scan output stateless."""
    return risk >= ALERT_RISK
