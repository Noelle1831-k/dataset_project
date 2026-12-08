"""SecureCam entities, status constants, and risk invariants."""

from dataclasses import dataclass

STATUS_ONLINE = "ONLINE"
STATUS_OFFLINE = "OFFLINE"
STATUS_TAMPERED = "TAMPERED"
STATUSES = (STATUS_ONLINE, STATUS_OFFLINE, STATUS_TAMPERED)

KIND_MOTION = "MOTION"
KIND_NETWORK = "NETWORK"
KIND_ACCESS = "ACCESS"
KIND_TAMPER = "TAMPER"
KIND_WEIGHTS = {
    KIND_MOTION: 1,
    KIND_NETWORK: 2,
    KIND_ACCESS: 3,
    KIND_TAMPER: 5,
}
KINDS = tuple(KIND_WEIGHTS)

STATUS_PENALTY = {STATUS_ONLINE: 0, STATUS_OFFLINE: 40, STATUS_TAMPERED: 120}
MAX_RISK = 1000
ALERT_LEVEL = 100
PRIORITY_MIN = 1
PRIORITY_MAX = 5
SEVERITY_MIN = 1
SEVERITY_MAX = 5


@dataclass
class Camera:
    """One monitored camera and its accumulated event load."""

    cid: str
    zone: str
    priority: int
    status: str = STATUS_ONLINE
    load: int = 0
    events: int = 0
    alerts: int = 0

    def risk(self):
        """Return the capped integer risk score."""
        raw = self.load + STATUS_PENALTY[self.status] + (self.priority - 1) * 3
        return MAX_RISK if raw > MAX_RISK else raw


def build_camera(cid, zone, priority):
    """Construct a validated fresh camera."""
    return Camera(cid=cid, zone=zone, priority=priority)


def normalize_status(token):
    """Resolve a status token case-insensitively."""
    value = token.upper()
    return value if value in STATUSES else None


def normalize_kind(token):
    """Resolve an event kind token case-insensitively."""
    value = token.upper()
    return value if value in KIND_WEIGHTS else None


def event_delta(severity, kind):
    """Compute the exact integer load added by an event."""
    return severity * KIND_WEIGHTS[kind]


def is_high_risk(camera):
    """Report whether a camera needs operator attention."""
    return camera.risk() >= ALERT_LEVEL
