"""Canvas snapshot history and deterministic multi-step rollback."""

from parser import parse_integer

HISTORY_LIMIT = 512


def push_snapshot(canvas):
    """Store the complete pre-mutation canvas, bounding memory to a fixed depth."""
    snapshot = (
        [row[:] for row in canvas.colors],
        [row[:] for row in canvas.owners],
    )
    if len(canvas.history) >= HISTORY_LIMIT:
        canvas.history.pop(0)
    canvas.history.append(snapshot)
    return len(canvas.history)


def restore_snapshot(canvas, snapshot):
    """Replace the live grid with a copied snapshot so it remains reusable."""
    canvas.colors = [row[:] for row in snapshot[0]]
    canvas.owners = [row[:] for row in snapshot[1]]


def command_undo(state, args):
    """Undo one or more recorded canvas mutations."""
    if not state.has_canvas():
        return ["ERR NO_CANVAS"]
    if len(args) > 1:
        return ["ERR SYNTAX"]
    steps = 1
    if args:
        steps, error = parse_integer(args[0], 1, HISTORY_LIMIT)
        if error is not None:
            return ["ERR " + error]
    canvas = state.canvas
    if not canvas.history:
        return ["ERR NO_HISTORY"]
    count = min(steps, len(canvas.history))
    snapshot = None
    for _ in range(count):
        snapshot = canvas.history.pop()
    restore_snapshot(canvas, snapshot)
    return ["OK UNDO %d %d" % (count, len(canvas.history))]
