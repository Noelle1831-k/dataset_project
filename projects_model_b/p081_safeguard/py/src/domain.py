"""Domain entities, enum-like constants and the integer risk model."""

DEVICE_TYPES = ("laptop", "mobile", "server")
POSTURE_MIN = 0
POSTURE_MAX = 100
SEV_MIN = 1
SEV_MAX = 5
RISK_MAX = 10000
QUARANTINE_RISK = 7000
PENALTY_PER_SEV = 260
PENALTY_CAP = 4000
DEPTH_MIN = 1
DEPTH_MAX = 3
STEPS_MIN = 1
STEPS_MAX = 100


def clamp(value, low, high):
    """Clamp an integer into an inclusive range."""
    if value < low:
        return low
    if value > high:
        return high
    return value


class Device:
    """A protected endpoint with its posture, threat history and risk."""

    __slots__ = ("dev_id", "dev_type", "posture", "sev_sum", "threats", "risk", "blocked", "seq")

    def __init__(self, dev_id, dev_type, posture, seq):
        self.dev_id = dev_id
        self.dev_type = dev_type
        self.posture = posture
        self.sev_sum = 0
        self.threats = 0
        self.risk = 0
        self.blocked = 0
        self.seq = seq
        self.recompute()

    def recompute(self):
        """Recompute the risk score and quarantine flag from current fields."""
        penalty = clamp(PENALTY_PER_SEV * self.sev_sum, 0, PENALTY_CAP)
        base = (POSTURE_MAX - self.posture) * 100
        self.risk = clamp(base + penalty, 0, RISK_MAX)
        self.blocked = 1 if self.risk >= QUARANTINE_RISK else 0


def build_device(dev_id, dev_type, posture, seq):
    """Construct a device only when the type literal is known."""
    if dev_type not in DEVICE_TYPES:
        return None
    return Device(dev_id, dev_type, posture, seq)


def to_state(device):
    """Freeze a device into a replayable tuple snapshot."""
    return (
        device.dev_id,
        device.dev_type,
        device.posture,
        device.sev_sum,
        device.threats,
        device.risk,
        device.blocked,
        device.seq,
    )


def from_state(state):
    """Rebuild a device object from a journal snapshot tuple."""
    device = Device.__new__(Device)
    device.dev_id = state[0]
    device.dev_type = state[1]
    device.posture = state[2]
    device.sev_sum = state[3]
    device.threats = state[4]
    device.risk = state[5]
    device.blocked = state[6]
    device.seq = state[7]
    return device


def apply_posture(device, posture, seq):
    """Set a posture value and refresh derived risk fields."""
    device.posture = posture
    device.seq = seq
    device.recompute()


def apply_threat(device, sev, seq):
    """Record one accepted threat severity and refresh derived risk fields."""
    device.sev_sum += sev
    device.threats += 1
    device.seq = seq
    device.recompute()
