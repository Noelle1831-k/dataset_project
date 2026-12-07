"""Undo stack holding full state snapshots recorded before each mutation."""

UNDO_MAX = 64
GRID_FIELD = "grid"
SHAPES_FIELD = "shapes"
UNDO_FIELD = "undo"


def capture(state):
    clone = []
    for item in state[SHAPES_FIELD]:
        clone.append(list(item))
    return (state[GRID_FIELD], clone)


def push(state, name):
    stack = state[UNDO_FIELD]
    stack.append((name, capture(state)))
    if len(stack) > UNDO_MAX:
        del stack[0]
    return len(stack)


def depth(state):
    return len(state[UNDO_FIELD])


def restore(state, frame):
    grid, shapes = frame
    state[GRID_FIELD] = grid
    state[SHAPES_FIELD] = [list(item) for item in shapes]


def undo(state):
    stack = state[UNDO_FIELD]
    if not stack:
        return None
    name, frame = stack.pop()
    restore(state, frame)
    return name


def peek_name(state):
    if not state[UNDO_FIELD]:
        return ""
    return state[UNDO_FIELD][-1][0]
