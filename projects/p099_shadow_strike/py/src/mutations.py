"""State transitions for target CRUD and strike resolution."""

import history as hist_mod
import store
from parser import CommandError, valid_name

MAX_TARGETS = 700


def add(state, history, tid, zone, difficulty, value):
    """Create one target after duplicate and capacity checks."""
    if not valid_name(zone):
        raise CommandError("BAD_ID")
    if tid in state.targets:
        raise CommandError("DUP_ID")
    if len(state.targets) >= MAX_TARGETS:
        raise CommandError("FULL")
    hist_mod.push(history, state)
    store.add_target(state, tid, zone, difficulty, value)
    state.turn += 1
    return "OK ADD " + tid


def update(state, history, tid, field, raw_value):
    """Change a zone or numeric target attribute."""
    target = store.find_target(state, tid)
    if target is None:
        raise CommandError("NOT_FOUND")
    field = field.lower()
    if field == "zone":
        if not valid_name(raw_value):
            raise CommandError("BAD_ID")
        new_zone = raw_value
        new_difficulty = target.difficulty
        new_value = target.value
    elif field == "difficulty":
        new_difficulty = _bounded(raw_value, 1, 100)
        new_zone = target.zone
        new_value = target.value
    elif field == "value":
        new_value = _bounded(raw_value, 0, 10000)
        new_zone = target.zone
        new_difficulty = target.difficulty
    else:
        raise CommandError("BAD_FIELD")
    hist_mod.push(history, state)
    target.zone = new_zone
    target.difficulty = new_difficulty
    target.value = new_value
    state.turn += 1
    return "OK UPDATE " + tid + " " + field


def remove(state, history, tid):
    """Delete an existing target."""
    if store.find_target(state, tid) is None:
        raise CommandError("NOT_FOUND")
    hist_mod.push(history, state)
    store.remove_target(state, tid)
    state.turn += 1
    return "OK REMOVE " + tid


def strike(state, history, tid, power, stealth):
    """Resolve one attack using integer effort and stable rewards."""
    target = store.find_target(state, tid)
    if target is None:
        raise CommandError("NOT_FOUND")
    if target.status != 0:
        raise CommandError("TARGET_DOWN")
    hist_mod.push(history, state)
    effort = power * 3 + stealth * 2 + (100 - target.difficulty)
    target.attempts += 1
    state.turn += 1
    if effort >= 240:
        gained = target.value * 2 + stealth * 5
        state.score += gained
        state.alert = max(0, state.alert - stealth * 2)
        state.combo += 1
        target.status = 1
        return "OK STRIKE " + tid + " HIT " + str(gained) + " " + str(state.score) + " " + str(state.alert)
    penalty = power // 2
    state.score -= penalty
    state.alert = min(1000, state.alert + target.difficulty // 2 + 10)
    state.combo = 0
    return "OK STRIKE " + tid + " MISS " + str(state.score) + " " + str(state.alert)


def _bounded(raw_value, low, high):
    """Parse a decimal command operand and enforce its range."""
    from parser import parse_int
    value = parse_int(raw_value)
    if value < low or value > high:
        raise CommandError("RANGE")
    return value
