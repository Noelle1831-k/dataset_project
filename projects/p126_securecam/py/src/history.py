"""Undo ring: capture pre-mutation snapshots and replay them backwards."""

import parser
import store


def push(state):
    """Record the state that exists right before the next mutation."""
    if len(state.history) >= store.MAX_HISTORY:
        del state.history[0]
    state.history.append(state.snapshot())


def depth(state):
    return len(state.history)


def do_undo(state, tokens):
    """UNDO [n] -- revert up to n recorded mutations, newest first."""
    if len(tokens) == 1:
        steps = 1
    elif len(tokens) == 2:
        code, steps = parser.parse_bounded(tokens[1], 0, 1000)
        if code is not None:
            return [code]
    else:
        return ["ERR ARG_COUNT"]
    available = depth(state)
    applied = steps
    if applied > available:
        applied = available
    if applied == 0:
        return ["OK UNDO 0"]
    keep = available - applied
    state.restore(state.history[keep])
    del state.history[keep:]
    return ["OK UNDO %d" % applied]


def peek(state):
    """Return the newest snapshot without mutating anything (used by replay)."""
    if not state.history:
        return None
    return state.history[len(state.history) - 1]
