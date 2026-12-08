"""Domain entities, canonical statuses and invariant guards."""
from dataclasses import dataclass

CHANNELS = ("NET", "PROC", "FILE")
ACTIVE = "ACTIVE"
BLOCKED = "BLOCKED"
QUARANTINED = "QUARANTINED"
CLEARED = "CLEARED"
STATUSES = (ACTIVE, BLOCKED, QUARANTINED, CLEARED)
MODES = (BLOCKED, QUARANTINED, CLEARED)
AUTO_BLOCK_SCORE = 85
BLOCK_FLOOR = 40
QUARANTINE_FLOOR = 20
SEVERITY_MAX = 100
CONFIDENCE_MAX = 10000
BYTES_MAX = 1000000000
OUTLIER_DELTA = 25


@dataclass
class Entity:
    """One analysed threat signal."""

    ident: str
    channel: str
    severity: int
    confidence: int
    status: str
    nbytes: int

    def score(self):
        """Integer risk score scaled to 0..100."""
        return (self.severity * self.confidence) // 10000

    def snapshot(self):
        """Flat tuple used by the rollback journal."""
        return (self.ident, self.channel, self.severity, self.confidence,
                self.status, self.nbytes)


def build_entity(ident, channel, severity, confidence, nbytes):
    """Construct an entity after range and enum verification."""
    if channel not in CHANNELS:
        return None, "ERR BAD_ARG"
    if severity < 0 or severity > SEVERITY_MAX:
        return None, "ERR BAD_ARG"
    if confidence < 0 or confidence > CONFIDENCE_MAX:
        return None, "ERR BAD_ARG"
    if nbytes < 0 or nbytes > BYTES_MAX:
        return None, "ERR BAD_ARG"
    return Entity(ident, channel, severity, confidence, ACTIVE, nbytes), None


def from_snapshot(row):
    """Rebuild an entity from a journal tuple."""
    return Entity(row[0], row[1], row[2], row[3], row[4], row[5])


def target_status(mode):
    """Map a CONTAIN mode onto the status it enforces."""
    if mode == "BLOCK":
        return BLOCKED
    if mode == "QUARANTINE":
        return QUARANTINED
    if mode == "CLEAR":
        return CLEARED
    return None


def policy_floor(status):
    """Minimum score required to enter the given status."""
    if status == BLOCKED:
        return BLOCK_FLOOR
    if status == QUARANTINED:
        return QUARANTINE_FLOOR
    return 0


def auto_status(score, status):
    """Return (status, auto_flag) after applying the auto-block policy."""
    if score >= AUTO_BLOCK_SCORE and status in (ACTIVE, QUARANTINED):
        return BLOCKED, 1
    return status, 0
