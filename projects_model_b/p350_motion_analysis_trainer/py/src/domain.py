"""Domain entities, kinematic constants and invariant guards."""

from dataclasses import dataclass, field

SPORTS = ("SPRINT", "JUMP", "LIFT", "SWIM", "SERVE", "DUNK")
JOINT_TARGETS = {
    "KNEE": 90,
    "ELBOW": 120,
    "HIP": 45,
    "ANKLE": 20,
    "SHOULDER": 160,
    "TORSO": 10,
}
JOINTS = tuple(JOINT_TARGETS.keys())
ANGLE_MIN = 0
ANGLE_MAX = 180
TICK_MIN = 0
TICK_MAX = 1000000
SCORE_MAX = 10000
DEVIATION_SPAN = 180
OVEREXTEND_LIMIT = 45
LOW_SAMPLE_LIMIT = 3
GRADE_BANDS = ((9000, "ELITE"), (8000, "STRONG"), (6500, "SOLID"), (5000, "DEVELOPING"))
FLAG_NONE = "NONE"


class DomainError(Exception):
    """Raised when a domain invariant rejects an otherwise well typed token."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


@dataclass
class Sample:
    """One captured joint angle reading at a monotonic tick."""

    tick: int
    joint: str
    angle: int
    deviation: int
    accuracy: int


@dataclass
class Athlete:
    """A registered athlete together with the captured sample stream."""

    aid: str
    sport: str
    last_tick: int = -1
    samples: list = field(default_factory=list)


def is_sport(value):
    """Return True when the token names a supported sport."""
    return value in SPORTS


def is_joint(value):
    """Return True when the token names a tracked joint."""
    return value in JOINT_TARGETS


def grade_for(score):
    """Map a basis-point score onto its grade label."""
    for floor, label in GRADE_BANDS:
        if score >= floor:
            return label
    return "NEEDS_WORK"


def sample_accuracy(joint, angle):
    """Compute (deviation, accuracy_bp) for one joint reading."""
    deviation = abs(angle - JOINT_TARGETS[joint])
    accuracy = SCORE_MAX - (deviation * SCORE_MAX) // DEVIATION_SPAN
    return deviation, accuracy


def build_athlete(aid, sport):
    """Build a fresh athlete entity after validating the sport token."""
    if not is_sport(sport):
        raise DomainError("SPORT")
    return Athlete(aid=aid, sport=sport)


def append_sample(athlete, tick, joint, angle):
    """Append a sample, enforcing joint membership and tick monotonicity."""
    if not is_joint(joint):
        raise DomainError("JOINT")
    if tick <= athlete.last_tick:
        raise DomainError("TICK_ORDER")
    deviation, accuracy = sample_accuracy(joint, angle)
    athlete.samples.append(Sample(tick, joint, angle, deviation, accuracy))
    athlete.last_tick = tick
    return accuracy


def flags_for(athlete):
    """Return the fixed-order flag list describing sample quality."""
    flags = []
    if len(athlete.samples) < LOW_SAMPLE_LIMIT:
        flags.append("LOW_SAMPLE")
    for sample in athlete.samples:
        if sample.deviation > OVEREXTEND_LIMIT:
            flags.append("OVEREXTEND")
            break
    return flags


def flags_text(flags):
    """Render a flag list as comma separated text or NONE."""
    return ",".join(flags) if flags else FLAG_NONE
