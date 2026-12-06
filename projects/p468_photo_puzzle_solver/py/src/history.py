"""Undo stack storing inverse operations for every puzzle mutation."""


class Action:
    """One reversible board transition."""

    def __init__(self, kind, a=0, b=0, degrees=0):
        self.kind = kind
        self.a = a
        self.b = b
        self.degrees = degrees


def record(puzzle, kind, a=0, b=0, degrees=0):
    puzzle.history.append(Action(kind, a, b, degrees))


def undo_one(puzzle):
    """Apply the inverse of the most recent action and remove it from the stack."""
    if not puzzle.history:
        return False
    action = puzzle.history.pop()
    if action.kind == "swap":
        puzzle.slots[action.a], puzzle.slots[action.b] = (
            puzzle.slots[action.b],
            puzzle.slots[action.a],
        )
        return True
    if action.kind == "rotate":
        piece = puzzle.slots[action.a]
        puzzle.rotations[piece] = (puzzle.rotations[piece] - action.degrees) % 360
        return True
    return False


def undo(puzzle, steps):
    """Rollback exactly steps actions, refusing to partially consume an overlong request."""
    if steps < 0 or steps > len(puzzle.history):
        return None
    for _ in range(steps):
        undo_one(puzzle)
    return steps
