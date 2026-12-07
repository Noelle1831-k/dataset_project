"""Bounded undo stack storing complete pre-mutation project snapshots."""

from parser import fail
from store import MAX_HISTORY


def record(project):
    project.history.append(project.export_state())
    while len(project.history) > MAX_HISTORY:
        project.history.pop(0)


def undo(project):
    if not project.history:
        return False
    state = project.history.pop()
    project.restore_state(state)
    return True


def undo_command(store, tokens):
    if len(tokens) != 2:
        return [fail("SYNTAX")]
    project = store.get(tokens[1])
    if project is None:
        return [fail("NO_PROJECT")]
    if not undo(project):
        return [fail("NO_UNDO")]
    return ["OK UNDO %d" % len(project.history)]
