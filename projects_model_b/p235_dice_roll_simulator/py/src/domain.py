"""Dice domain constants, deterministic generator and exact scoring rules."""
LIMITS = {"sides": (2, 100), "count": (1, 10), "seed": (0, 2147483646), "threshold": (0, 2000)}
DEFAULTS = {"sides": 6, "count": 2, "seed": 1, "threshold": 0}
REPEAT = (1, 50)
REPORT_K = (1, 10)
MAX_ROLLS = 2048
RNG_MOD = 2147483647
RNG_MUL = 48271

def advance(state, sides):
    """Advance MINSTD and return (new_state, die_face)."""
    nxt = (state * RNG_MUL) % RNG_MOD
    return nxt, (nxt % sides) + 1

def is_uniform(values):
    """True when at least two dice all share one face."""
    if len(values) < 2:
        return False
    first = values[0]
    for value in values:
        if value != first:
            return False
    return True

def is_straight(values):
    """True for a strict consecutive straight of three or more dice."""
    if len(values) < 3:
        return False
    uniq = sorted(set(values))
    if len(uniq) != len(values):
        return False
    for index in range(1, len(uniq)):
        if uniq[index] != uniq[index - 1] + 1:
            return False
    return True

def tally(values):
    """Count faces; returns a face -> count map."""
    counts = {}
    for value in values:
        counts[value] = counts.get(value, 0) + 1
    return counts

def score(values):
    """Exact integer score for one dice set."""
    total = 0
    for value in values:
        total += value
    result = total * 100
    if is_uniform(values):
        result += 500
    if is_straight(values):
        result += 300
    if max(tally(values).values()) >= 3:
        result += 200
    return result

def describe(values):
    """Return the EVAL fact packet for a dice list."""
    return {
        "sum": sum(values),
        "min": min(values),
        "max": max(values),
        "distinct": len(set(values)),
        "straight": 1 if is_straight(values) else 0,
        "uniform": 1 if is_uniform(values) else 0,
        "score": score(values),
    }

def build_roll(roll_id, values):
    """Create a roll record with immutable facts."""
    facts = describe(values)
    facts["id"] = roll_id
    facts["dice"] = list(values)
    return facts
