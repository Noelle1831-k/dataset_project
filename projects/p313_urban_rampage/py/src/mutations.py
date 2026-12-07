"""State transitions for ADD and ACT with invariant/alert checks."""

import store
from parser import parse_range, valid_name

KINDS = ("raid", "stealth", "bribe", "recruit", "patrol")
MAG_MIN = 1
MAG_MAX = 500


def clamp(val, lo, hi):
    if val < lo:
        return lo
    if val > hi:
        return hi
    return val


def parse_add(tokens):
    """Validate ADD arguments; return (error_code, fields)."""
    if len(tokens) != 6:
        return ("ERR ADD_ARGS", None)
    did = parse_range(tokens[0], 1, 1000000)
    name = tokens[1]
    heat = parse_range(tokens[2], 0, store.MAX_HEAT)
    crew = parse_range(tokens[3], 0, store.MAX_CREW)
    crimes = parse_range(tokens[4], 0, store.MAX_CRIMES)
    level = parse_range(tokens[5], 1, store.MAX_LEVEL)
    if not valid_name(name):
        return ("ERR BAD_NAME", None)
    if did is None or heat is None or crew is None:
        return ("ERR ADD_ARGS", None)
    if crimes is None or level is None:
        return ("ERR RANGE", None)
    return (None, (did, name, heat, crew, crimes, level))


def parse_act(tokens):
    """Validate ACT arguments; return (error_code, (did, kind, magnitude))."""
    if len(tokens) != 3:
        return ("ERR ACT_ARGS", None)
    did = parse_range(tokens[0], 1, 1000000)
    kind = tokens[1]
    mag = parse_range(tokens[2], MAG_MIN, MAG_MAX)
    if did is None:
        return ("ERR ACT_ARGS", None)
    if kind not in KINDS:
        return ("ERR KIND", None)
    if mag is None:
        return ("ERR MAGNITUDE", None)
    return (None, (did, kind, mag))


def compute_act(node, kind, mag):
    """Pure delta computation: returns (heat, crew, crimes) after the action."""
    heat = node.heat
    crew = node.crew
    crimes = node.crimes
    if kind == "raid":
        crimes = clamp(crimes + mag, 0, store.MAX_CRIMES)
        heat = clamp(heat + mag * 3, 0, store.MAX_HEAT)
        if crew > 0:
            crew -= 1
    elif kind == "stealth":
        crimes = clamp(crimes + mag * 2, 0, store.MAX_CRIMES)
        heat = clamp(heat - mag * 2, 0, store.MAX_HEAT)
    elif kind == "bribe":
        heat = clamp(heat - mag * 5, 0, store.MAX_HEAT)
    elif kind == "recruit":
        crew = clamp(crew + mag, 0, store.MAX_CREW)
        heat = clamp(heat + 1, 0, store.MAX_HEAT)
    elif kind == "patrol":
        heat = clamp(heat - mag, 0, store.MAX_HEAT)
        crimes = clamp(crimes + 1, 0, store.MAX_CRIMES)
    return (heat, crew, crimes)


def apply_add(world, fields, history):
    """Insert a district and record the creation for later undo."""
    did, name, heat, crew, crimes, level = fields
    if world.find(did) is not None:
        return (["ERR DUP_ID"], 0)
    node = store.District(did, name, heat, crew, crimes, level)
    if not world.add(node):
        return (["ERR CAPACITY"], 0)
    history.record_create(node.snapshot())
    return (["OK ADD %d" % did], 1)


def apply_act(world, args, history):
    """Apply one action, record the inverse snapshot and emit result lines."""
    did, kind, mag = args
    node = world.find(did)
    if node is None:
        return (["ERR NO_ID"], 0)
    before = node.snapshot()
    heat, crew, crimes = compute_act(node, kind, mag)
    node.heat = heat
    node.crew = crew
    node.crimes = crimes
    history.record_update(before)
    lines = []
    if heat > world.heat_limit:
        lines.append("ALERT %d %d" % (did, heat))
    else:
        lines.append("OK ACT %d %d %d %d" % (did, heat, crimes, crew))
    return (lines, 1)
