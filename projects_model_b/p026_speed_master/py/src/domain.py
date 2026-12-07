"""Domain entities, invariants and policy cuts for Speed Master."""
from dataclasses import dataclass

CAR_CLASSES = ("gt", "formula", "rally")
TIER_CUTS = ((20000, "S"), (14000, "A"), (7000, "B"))
POWER_RANGE = (1, 2000)
GRIP_RANGE = (0, 10000)
LENGTH_RANGE = (100, 100000)
CORNERS_RANGE = (1, 200)
PAR_RANGE = (1000, 600000)
TIME_RANGE = (1000, 900000)
BOOST_RANGE = (0, 10)


@dataclass
class Car:
    """A registered high-performance vehicle."""

    ident: str
    klass: str
    power: int
    grip: int


@dataclass
class Track:
    """A time-trial circuit with a reference par lap."""

    ident: str
    length: int
    corners: int
    par: int


@dataclass
class Lap:
    """One recorded attempt, kept immutable inside the journal state."""

    car: str
    track: str
    time: int
    boost: int
    clean: int


def classify(raw):
    """Normalise a class token, rejecting anything outside the garage roster."""
    low = raw.lower()
    if low not in CAR_CLASSES:
        raise ValueError("BAD_ARG")
    return low


def build_car(ident, klass, power, grip):
    """Assemble a car after range checks have been applied."""
    return Car(ident=ident, klass=klass, power=power, grip=grip)


def build_track(ident, length, corners, par):
    """Assemble a track descriptor."""
    return Track(ident=ident, length=length, corners=corners, par=par)


def build_lap(car, track, time, boost, clean):
    """Assemble an immutable lap attempt."""
    return Lap(car=car, track=track, time=time, boost=boost, clean=clean)


def tier_for(score):
    """Map a form score onto the public S/A/B/C ladder."""
    for cut, name in TIER_CUTS:
        if score >= cut:
            return name
    return "C"


def form_score(car, clean_laps, boost_total):
    """Integer performance index with an explicit clamp at zero."""
    base = car.power * 12 + car.grip // 50 + clean_laps * 8
    penalty = boost_total * 3
    total = base - penalty
    if total < 0:
        return 0
    return total


def snapshot(cars, tracks, laps):
    """Copy registry state so the journal can replay it later."""
    return (dict(cars), dict(tracks), list(laps))
