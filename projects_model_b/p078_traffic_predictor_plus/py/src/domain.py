"""Domain entities, invariants, and deterministic traffic forecasts."""

from dataclasses import dataclass

STATUS_OPEN = 0
STATUS_CLOSED = 1
INCIDENT_PENALTY_BPS = 900
CONGESTION_CAP_BPS = 10000

# Demand multipliers in basis points for horizons 1 through 24.
DEMAND_FACTORS = (
    6200, 5600, 5200, 5400, 6100, 7200, 8500, 9600,
    10400, 10100, 9300, 9000, 9200, 9500, 9800, 10300,
    11000, 11800, 12200, 11400, 9800, 8500, 7600, 6900,
)


@dataclass
class Segment:
    """A directed road segment and its traffic state."""
    sid: str
    origin: str
    dest: str
    length_m: int
    speed_kph: int
    capacity_vph: int
    volume_vph: int
    incidents: int
    status: int
    seq: int


def status_name(status):
    """Render the stable textual mode."""
    return "closed" if status == STATUS_CLOSED else "open"


def base_time_sec(segment):
    """Compute free-flow traversal time, rounded down in whole seconds."""
    return (segment.length_m * 3600) // (segment.speed_kph * 1000)


def demand_volume(segment, horizon):
    """Forecast volume with the horizon's integer demand multiplier."""
    factor = DEMAND_FACTORS[horizon - 1]
    return (segment.volume_vph * factor) // 10000


def congestion_bps(segment, horizon):
    """Return capped congestion pressure in basis points."""
    if segment.status == STATUS_CLOSED:
        return CONGESTION_CAP_BPS
    predicted = demand_volume(segment, horizon)
    pressure = (predicted * 10000) // segment.capacity_vph
    pressure += segment.incidents * INCIDENT_PENALTY_BPS
    return min(CONGESTION_CAP_BPS, pressure)


def delay_sec(segment, horizon):
    """Compute predicted traversal time over the free-flow baseline."""
    base = base_time_sec(segment)
    return base + (base * congestion_bps(segment, horizon)) // 10000


def level_name(value):
    """Bucket a congestion score into a human-readable severity level."""
    if value >= 8500:
        return "severe"
    if value >= 6500:
        return "heavy"
    if value >= 4000:
        return "moderate"
    return "free"


def invariant(segment):
    """Return True when all persisted entity fields remain in valid ranges."""
    return (1 <= segment.length_m <= 200000
            and 1 <= segment.speed_kph <= 200
            and 1 <= segment.capacity_vph <= 100000
            and 0 <= segment.volume_vph <= 100000
            and 0 <= segment.incidents <= 10
            and segment.status in (STATUS_OPEN, STATUS_CLOSED))
