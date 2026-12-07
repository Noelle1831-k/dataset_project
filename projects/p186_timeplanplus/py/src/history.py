"""Snapshot undo/redo stacks with bounded depth and inverse replay."""

from store import UNDO_LIMIT, clone_state, restore_state


def trim_stack(stack):
    overflow = len(stack) - UNDO_LIMIT
    while overflow > 0:
        del stack[0]
        overflow -= 1


def push_snapshot(state):
    stack = state['undo']
    stack.append(clone_state(state))
    trim_stack(stack)


def undo_depth(state):
    return len(state['undo'])


def redo_depth(state):
    return len(state['redo'])


def do_undo(state):
    stack = state['undo']
    if len(stack) == 0:
        return 'ERR NO_UNDO'
    current = clone_state(state)
    snapshot = stack.pop()
    redos = state['redo']
    redos.append(current)
    trim_stack(redos)
    restore_state(state, snapshot)
    return 'OK UNDO %d %d' % (len(stack), len(redos))


def do_redo(state):
    redos = state['redo']
    if len(redos) == 0:
        return 'ERR NO_REDO'
    current = clone_state(state)
    snapshot = redos.pop()
    undo = state['undo']
    undo.append(current)
    trim_stack(undo)
    restore_state(state, snapshot)
    return 'OK REDO %d %d' % (len(undo), len(redos))
