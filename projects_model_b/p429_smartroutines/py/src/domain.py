"""Domain entities, enum tables and invariant-checked entity builders."""

from dataclasses import dataclass

from lexer import (EQUIPS, GOALS, MUSCLES, in_range, parse_enum, parse_id,
                   parse_int, parse_name)

MAX_ENTRIES = 6
GOAL_MUSCLES = {
    "strength": ("legs", "arms", "back"),
    "cardio": ("cardio", "legs"),
    "mobility": ("core", "back"),
}


class DomainError(Exception):
    """Carries a protocol error code back to the router."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


@dataclass(frozen=True)
class Exercise:
    ex_id: str
    name: str
    muscle: str
    minutes: int
    intensity: int
    equip: str


@dataclass(frozen=True)
class Profile:
    uid: str
    level: int
    goal: str
    minutes: int
    equip: str


@dataclass(frozen=True)
class Routine:
    rid: str
    uid: str
    entries: tuple
    minutes: int
    load: int
    focus: str


@dataclass(frozen=True)
class LogEntry:
    uid: str
    rid: str
    minutes: int
    effort: int
    score: int


def _int_field(text, low, high):
    value, ok = parse_int(text)
    if not ok:
        raise DomainError("TYPE")
    if not in_range(value, low, high):
        raise DomainError("RANGE")
    return value


def build_exercise(args):
    """ADD id name muscle minutes intensity equip."""
    ex_id = parse_id(args[0])
    name = parse_name(args[1])
    muscle = parse_enum(args[2], MUSCLES)
    if ex_id is None or name is None or muscle is None:
        raise DomainError("TYPE")
    minutes = _int_field(args[3], 1, 120)
    intensity = _int_field(args[4], 1, 5)
    equip = parse_enum(args[5], EQUIPS)
    if equip is None:
        raise DomainError("TYPE")
    return Exercise(ex_id, name, muscle, minutes, intensity, equip)


def build_update(args):
    """UPDATE id minutes intensity equip."""
    ex_id = parse_id(args[0])
    if ex_id is None:
        raise DomainError("TYPE")
    minutes = _int_field(args[1], 1, 120)
    intensity = _int_field(args[2], 1, 5)
    equip = parse_enum(args[3], EQUIPS)
    if equip is None:
        raise DomainError("TYPE")
    return ex_id, minutes, intensity, equip


def build_profile(args):
    """PROFILE uid level goal minutes equip."""
    uid = parse_id(args[0])
    if uid is None:
        raise DomainError("TYPE")
    level = _int_field(args[1], 1, 5)
    goal = parse_enum(args[2], GOALS)
    if goal is None:
        raise DomainError("TYPE")
    minutes = _int_field(args[3], 10, 600)
    equip = parse_enum(args[4], EQUIPS)
    if equip is None:
        raise DomainError("TYPE")
    return Profile(uid, level, goal, minutes, equip)


def build_log_args(args):
    """LOG uid rid minutes effort."""
    uid = parse_id(args[0])
    rid = parse_id(args[1])
    if uid is None or rid is None:
        raise DomainError("TYPE")
    minutes = _int_field(args[2], 1, 300)
    effort = _int_field(args[3], 1, 5)
    return uid, rid, minutes, effort


def target_intensity(profile):
    """Goal-specific intensity the generator aims at."""
    if profile.goal == "strength":
        return profile.level
    if profile.goal == "cardio":
        return min(5, profile.level + 1)
    return 2


def build_routine(rid, profile, library):
    """Filter eligible exercises, rank them, then greedily pack a routine."""
    wanted = GOAL_MUSCLES[profile.goal]
    limit = min(5, profile.level + 1)
    target = target_intensity(profile)
    eligible = []
    for ex in library:
        if ex.equip not in ("none", profile.equip):
            continue
        if ex.intensity > limit:
            continue
        eligible.append(ex)
    if not eligible:
        raise DomainError("NOEXERCISE")
    eligible.sort(key=lambda ex: (0 if ex.muscle in wanted else 1,
                                  abs(ex.intensity - target), ex.minutes, ex.ex_id))
    picked = []
    total = 0
    loads = {}
    for ex in eligible:
        if len(picked) >= MAX_ENTRIES:
            break
        if total + ex.minutes > profile.minutes:
            continue
        picked.append(ex.ex_id)
        total += ex.minutes
        loads[ex.muscle] = loads.get(ex.muscle, 0) + ex.minutes * ex.intensity
    if not picked:
        raise DomainError("RANGE")
    focus = min(loads, key=lambda muscle: (-loads[muscle], muscle))
    return Routine(rid, profile.uid, tuple(picked), total, sum(loads.values()), focus)
