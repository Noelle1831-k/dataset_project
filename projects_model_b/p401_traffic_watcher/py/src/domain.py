"""Domain constants, segment entities and exact congestion scoring."""
from dataclasses import dataclass, replace

FREE = "FREE"
BUSY = "BUSY"
HEAVY = "HEAVY"
GRIDLOCK = "GRIDLOCK"
STATUSES = (FREE, BUSY, HEAVY, GRIDLOCK)
STATUS_INDEX = {name: index for index, name in enumerate(STATUSES)}
SPEED_MIN, SPEED_MAX = 0, 200
FLOW_MIN, FLOW_MAX = 0, 10000
OCC_MIN, OCC_MAX = 0, 10000
SCORE_MAX = 10000


@dataclass(frozen=True)
class Segment:
    """An immutable observation snapshot of one monitored road segment."""

    id: str
    name: str
    speed: int
    flow: int
    occ: int
    score: int
    status: str

    def clone(self):
        return replace(self)


def speed_gap_bp(speed):
    gap = 100 - speed
    if gap < 0:
        gap = 0
    return min(SCORE_MAX, gap * 100)


def flow_pressure_bp(flow):
    return min(SCORE_MAX, flow * 2)


def score_for(speed, flow, occ):
    """Compute a capped 0..10000 congestion score using floor division."""
    raw = (occ * 6 + speed_gap_bp(speed) * 3 + flow_pressure_bp(flow)) // 10
    return min(SCORE_MAX, raw)


def classify(score):
    """Map a score to its deterministic operational status band."""
    if score < 2500:
        return FREE
    if score < 5000:
        return BUSY
    if score < 7500:
        return HEAVY
    return GRIDLOCK


def validate_observation(speed, flow, occ):
    if speed < SPEED_MIN or speed > SPEED_MAX:
        raise ValueError("speed")
    if flow < FLOW_MIN or flow > FLOW_MAX:
        raise ValueError("flow")
    if occ < OCC_MIN or occ > OCC_MAX:
        raise ValueError("occ")


def build_segment(segment_id, name, speed, flow, occ):
    """Build a validated segment and derive its score/status invariants."""
    if not segment_id or not name:
        raise ValueError("identity")
    validate_observation(speed, flow, occ)
    score = score_for(speed, flow, occ)
    return Segment(segment_id, name, speed, flow, occ, score, classify(score))


def with_observation(segment, speed, flow, occ):
    """Return a fresh segment with new readings while preserving identity."""
    validate_observation(speed, flow, occ)
    score = score_for(speed, flow, occ)
    return replace(segment, speed=speed, flow=flow, occ=occ,
                   score=score, status=classify(score))


def is_status(value):
    return value in STATUS_INDEX
