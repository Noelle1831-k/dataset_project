"""Undo stack recording and inverse replay."""

MAX_HISTORY = 50000


def push(state, action):
    """Append one successful state transition to the bounded undo stack."""
    state.history.append(action)
    if len(state.history) > MAX_HISTORY:
        del state.history[0]


def clear(state):
    """Discard all undo records when a new level starts."""
    state.history = []


def undo(state):
    """Replay the inverse of the latest action and return its kind."""
    if len(state.history) == 0:
        return None
    action = state.history.pop()
    kind = action[0]
    if kind == "P":
        state.set_arrow(action[1], action[2], None)
    elif kind == "R":
        state.set_arrow(action[1], action[2], action[3])
    elif kind == "S":
        state.pos = (action[1], action[2])
        state.moves = action[3]
        state.won = bool(action[4])
    return kind
