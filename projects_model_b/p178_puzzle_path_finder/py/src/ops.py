"""Stateful board operations with policy checks and explicit status codes."""

from domain import (COMPLETE, RUNNING, STUCK, build_arrow, dir_index,
                    dir_name, rotate_index)
from lexer import decode_cell, decode_ident, decode_int, lookup, reject_unknown


def failure(code):
    """Uniform failure envelope: (code, None)."""
    return (code, None)


def ok(line):
    """Uniform success envelope carrying the reply line."""
    return (None, line)


def read_int(pairs, key, required=True):
    """Return (error_code, value) for a bounded integer argument."""
    raw = lookup(pairs, key)
    if raw is None:
        return ("MISSING_ARG" if required else None, None)
    value = decode_int(raw)
    if value is None:
        return ("BAD_TYPE", None)
    return (None, value)


def op_init(reg, pairs):
    """Reset the board from a size / start / goal triple."""
    if reject_unknown(pairs, ("size", "start", "goal")):
        return failure("BAD_ARG")
    code, size = read_int(pairs, "size")
    if code is not None:
        return failure(code)
    raw_start = lookup(pairs, "start")
    raw_goal = lookup(pairs, "goal")
    if raw_start is None or raw_goal is None:
        return failure("MISSING_ARG")
    start = decode_cell(raw_start)
    goal = decode_cell(raw_goal)
    if start is None or goal is None:
        return failure("BAD_TYPE")
    if size < 2 or size > 16:
        return failure("RANGE")
    if start == goal:
        return failure("BAD_CELL")
    for cell in (start, goal):
        if not (0 <= cell[0] < size and 0 <= cell[1] < size):
            return failure("RANGE")
    reg.reset(size, start, goal)
    return ok("INIT size=%d start=%d,%d goal=%d,%d" % (size, start[0], start[1], goal[0], goal[1]))


def op_wall(reg, pairs):
    """Toggle a wall block on one free interior cell."""
    if not reg.active:
        return failure("NO_LEVEL")
    if reject_unknown(pairs, ("x", "y")):
        return failure("BAD_ARG")
    code, x = read_int(pairs, "x")
    if code is not None:
        return failure(code)
    code, y = read_int(pairs, "y")
    if code is not None:
        return failure(code)
    if not reg.in_bounds(x, y):
        return failure("RANGE")
    if (x, y) == reg.start or (x, y) == reg.goal:
        return failure("BAD_CELL")
    if reg.arrow_at(x, y) is not None:
        return failure("OCCUPIED")
    if (x, y) in reg.walls:
        reg.walls.discard((x, y))
        state = 0
    else:
        reg.walls.add((x, y))
        state = 1
    return ok("WALL x=%d y=%d on=%d count=%d" % (x, y, state, reg.wall_count()))


def op_place(reg, pairs):
    """Add a unique arrow to an unoccupied cell."""
    if not reg.active:
        return failure("NO_LEVEL")
    if reject_unknown(pairs, ("id", "x", "y", "dir")):
        return failure("BAD_ARG")
    for key in ("id", "x", "y", "dir"):
        if lookup(pairs, key) is None:
            return failure("MISSING_ARG")
    ident = decode_ident(lookup(pairs, "id"))
    if ident is None:
        return failure("BAD_ID")
    code, x = read_int(pairs, "x")
    if code is not None:
        return failure(code)
    code, y = read_int(pairs, "y")
    if code is not None:
        return failure(code)
    idx = dir_index(lookup(pairs, "dir"))
    if idx is None:
        return failure("BAD_ARG")
    if ident in reg.arrows:
        return failure("DUP_ID")
    if not reg.in_bounds(x, y):
        return failure("RANGE")
    if (x, y) in reg.walls or reg.arrow_at(x, y) is not None:
        return failure("OCCUPIED")
    arrow = build_arrow(ident, x, y, idx)
    if arrow is None or not reg.add_arrow(arrow):
        return failure("FULL")
    return ok("PLACE id=%s x=%d y=%d dir=%s count=%d" % (ident, x, y, dir_name(idx), reg.arrow_count()))


def op_rotate(reg, pairs):
    """Rotate an existing arrow clockwise by steps modulo four."""
    if not reg.active:
        return failure("NO_LEVEL")
    if reject_unknown(pairs, ("id", "steps")):
        return failure("BAD_ARG")
    if lookup(pairs, "id") is None:
        return failure("MISSING_ARG")
    ident = decode_ident(lookup(pairs, "id"))
    if ident is None:
        return failure("BAD_ID")
    code, steps = read_int(pairs, "steps", required=False)
    if code is not None:
        return failure(code)
    if steps is None:
        steps = 1
    if steps < 0 or steps > 999:
        return failure("RANGE")
    arrow = reg.arrows.get(ident)
    if arrow is None:
        return failure("NOT_FOUND")
    arrow.dir = rotate_index(arrow.dir, steps)
    return ok("ROTATE id=%s dir=%s steps=%d" % (ident, dir_name(arrow.dir), steps % 4))


def op_step(reg, pairs):
    """Advance the walker tick by tick along the arrow under its feet."""
    if not reg.active:
        return failure("NO_LEVEL")
    if reject_unknown(pairs, ("n",)):
        return failure("BAD_ARG")
    code, count = read_int(pairs, "n", required=False)
    if code is not None:
        return failure(code)
    if count is None:
        count = 1
    if count < 1 or count > 999:
        return failure("RANGE")
    if reg.status != RUNNING:
        return failure("STATE")
    moved = 0
    while moved < count and reg.status == RUNNING:
        arrow = reg.arrow_at(reg.pos[0], reg.pos[1])
        if arrow is None:
            reg.status = STUCK
            break
        nx = reg.pos[0] + arrow.delta()[0]
        ny = reg.pos[1] + arrow.delta()[1]
        if not reg.in_bounds(nx, ny) or (nx, ny) in reg.walls:
            reg.status = STUCK
            break
        reg.pos = (nx, ny)
        reg.ticks += 1
        moved += 1
        if reg.pos == reg.goal:
            reg.status = COMPLETE
            break
    reg.steps += 1
    return ok("STEP ticks=%d pos=%d,%d status=%s" % (reg.ticks, reg.pos[0], reg.pos[1], reg.status))


def op_undo(reg, journal, pairs):
    """Roll the board back through the recorded snapshot stack."""
    if reject_unknown(pairs, ("n",)):
        return failure("BAD_ARG")
    code, count = read_int(pairs, "n", required=False)
    if code is not None:
        return failure(code)
    if count is None:
        count = 1
    if count < 1 or count > 999:
        return failure("RANGE")
    if journal.depth() == 0:
        return failure("EMPTY")
    taken, restored = journal.replay(count)
    reg.restore(restored)
    return ok("UNDO n=%d depth=%d status=%s pos=%d,%d ticks=%d" % (
        taken, journal.depth(), reg.status, reg.pos[0], reg.pos[1], reg.ticks))


def op_remove(reg, pairs):
    """Delete one arrow by identifier and report the remaining count."""
    if not reg.active:
        return failure("NO_LEVEL")
    if reject_unknown(pairs, ("id",)):
        return failure("BAD_ARG")
    raw = lookup(pairs, "id")
    if raw is None:
        return failure("MISSING_ARG")
    ident = decode_ident(raw)
    if ident is None:
        return failure("BAD_ID")
    if ident not in reg.arrows:
        return failure("NOT_FOUND")
    del reg.arrows[ident]
    return ok("REMOVE id=%s count=%d" % (ident, reg.arrow_count()))
