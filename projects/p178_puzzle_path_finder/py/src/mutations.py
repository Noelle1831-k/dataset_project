"""State transitions for setup, arrow editing, and one-cell movement."""

import history
import parser


def do_init(state, args):
    """Validate and atomically install a new level."""
    if len(args) < 6 or (len(args) - 6) % 2 != 0:
        return "ERR BAD_ARGS"
    values = []
    for index in range(6):
        number = parser.parse_int(args[index])
        if number is None:
            return "ERR BAD_NUM"
        values.append(number)
    width, height, sx, sy, gx, gy = values
    if not parser.in_bounds(width, height, sx, sy) or not parser.in_bounds(width, height, gx, gy):
        return "ERR RANGE"
    if width < parser.MIN_DIM or height < parser.MIN_DIM:
        return "ERR RANGE"
    if width > parser.MAX_DIM or height > parser.MAX_DIM:
        return "ERR RANGE"
    if (sx, sy) == (gx, gy):
        return "ERR SAME_POINT"
    wall_pairs = []
    seen = set()
    offset = 6
    while offset < len(args):
        wx = parser.parse_int(args[offset])
        wy = parser.parse_int(args[offset + 1])
        if wx is None or wy is None:
            return "ERR BAD_NUM"
        if not parser.in_bounds(width, height, wx, wy):
            return "ERR RANGE"
        pair = (wx, wy)
        if pair in seen:
            return "ERR DUP_WALL"
        if pair == (sx, sy) or pair == (gx, gy):
            return "ERR OCCUPIED"
        seen.add(pair)
        wall_pairs.append((wx - 1, wy - 1))
        offset += 2
    state.reset(width, height, sx - 1, sy - 1, gx - 1, gy - 1, wall_pairs)
    history.clear(state)
    state.levels += 1
    return "OK INIT w=%d h=%d start=%d,%d goal=%d,%d walls=%d" % (
        width, height, sx, sy, gx, gy, len(wall_pairs))


def do_place(state, args):
    """Create an arrow after checking arity, coordinates, and occupancy."""
    if len(args) != 3:
        return "ERR BAD_ARGS"
    x = parser.parse_int(args[0])
    y = parser.parse_int(args[1])
    direction = parser.parse_dir(args[2])
    if x is None or y is None or direction is None:
        return "ERR BAD_ARGS"
    if not state.coord_inside(x, y):
        return "ERR RANGE"
    px, py = x - 1, y - 1
    if state.wall_at(px, py) or state.is_goal(px, py) or state.arrow_at(px, py) is not None:
        return "ERR OCCUPIED"
    state.set_arrow(px, py, direction)
    history.push(state, ("P", px, py))
    state.places += 1
    return "OK PLACE %d %d %s arrows=%d" % (x, y, direction, state.arrow_count)


def do_rotate(state, args):
    """Rotate one existing arrow clockwise, recording the old direction."""
    if len(args) != 2:
        return "ERR BAD_ARGS"
    x = parser.parse_int(args[0])
    y = parser.parse_int(args[1])
    if x is None or y is None:
        return "ERR BAD_ARGS"
    if not state.coord_inside(x, y):
        return "ERR RANGE"
    px, py = x - 1, y - 1
    old = state.arrow_at(px, py)
    if old is None:
        return "ERR NO_ARROW"
    new = parser.rotate_dir(old)
    state.set_arrow(px, py, new)
    history.push(state, ("R", px, py, old))
    state.rotates += 1
    return "OK ROTATE %d %d %s->%s arrows=%d" % (
        x, y, old, new, state.arrow_count)


def do_step(state, args):
    """Move the token by one arrow, blocking walls and out-of-grid targets."""
    if len(args) != 0:
        return "ERR BAD_ARGS"
    if state.won:
        return "ERR ALREADY_WON"
    px, py = state.pos
    direction = state.arrow_at(px, py)
    if direction is None:
        return "ERR NO_ARROW"
    nx, ny = px, py
    if direction == "U":
        ny -= 1
    elif direction == "D":
        ny += 1
    elif direction == "L":
        nx -= 1
    else:
        nx += 1
    if not state.in_bounds(nx, ny) or state.wall_at(nx, ny):
        return "ERR BLOCKED"
    history.push(state, ("S", px, py, state.moves, 1 if state.won else 0))
    state.pos = (nx, ny)
    state.moves += 1
    state.steps += 1
    if state.is_goal(nx, ny):
        state.won = True
        state.wins += 1
        return "OK STEP pos=%d,%d moves=%d WIN" % (nx + 1, ny + 1, state.moves)
    return "OK STEP pos=%d,%d moves=%d" % (nx + 1, ny + 1, state.moves)
