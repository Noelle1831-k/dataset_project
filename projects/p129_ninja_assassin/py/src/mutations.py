"""Create, move and strike state transitions with invariant checks."""

from parser import MAX_REACH, MAX_ARMOR, MAX_PRI
from store import Target, add_target, find_target, target_value


def spawn(mission, tid, pos, pri, armor):
    """Register a new mark; duplicates are rejected before touching state."""
    if find_target(mission, tid) is not None:
        return None, "ERR DUP_ID"
    if pos < 0 or pos > mission.tiles:
        return None, "ERR BOUNDS"
    if pri < 1 or pri > MAX_PRI or armor < 0 or armor > MAX_ARMOR:
        return None, "ERR RANGE"
    t = Target(tid, pos, pri, armor)
    add_target(mission, t)
    return "OK SPAWN id=%s pos=%d pri=%d armor=%d total=%d" % (
        tid, pos, pri, armor, len(mission.targets)), None


def advance(mission, steps, silent):
    """Walk the corridor. Silent steps cost double energy but add no noise."""
    if steps == 0:
        return None, "ERR RANGE"
    dist = steps if steps > 0 else -steps
    target_pos = mission.pos + steps
    if target_pos < 0 or target_pos > mission.tiles:
        return None, "ERR BOUNDS"
    cost = dist * 2 if silent else dist
    if cost > mission.energy:
        return None, "ERR NO_ENERGY"
    mission.energy -= cost
    mission.pos = target_pos
    if silent:
        mission.combo += 1
    else:
        mission.noise += dist
        mission.combo = 0
    verb = "SNEAK" if silent else "MOVE"
    return "OK %s pos=%d energy=%d noise=%d" % (
        verb, mission.pos, mission.energy, mission.noise), None


def strike(mission, tid):
    """Assassinate a mark that is alive, in reach and affordable."""
    t = find_target(mission, tid)
    if t is None:
        return None, "ERR NO_TARGET"
    if not t.alive:
        return None, "ERR DEAD"
    dist = mission.pos - t.pos
    if dist < 0:
        dist = -dist
    if dist > MAX_REACH:
        return None, "ERR OUT_OF_REACH"
    cost = 1 + t.armor // 10
    if cost > mission.energy:
        return None, "ERR NO_ENERGY"
    mission.energy -= cost
    mission.noise += t.pri
    mission.combo += 1
    t.alive = False
    mission.kills += 1
    gained = target_value(mission, t) + mission.combo * 10
    mission.score += gained
    return "OK STRIKE id=%s score=%d combo=%d total=%d energy=%d noise=%d" % (
        tid, gained, mission.combo, mission.score, mission.energy,
        mission.noise), None
