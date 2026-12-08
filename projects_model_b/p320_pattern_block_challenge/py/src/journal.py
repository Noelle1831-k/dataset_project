"""Deep snapshot journal and replay support for UNDO."""
from domain import Block

class Journal:
    """A stack of pre-mutation engine snapshots."""
    def __init__(self):
        self.stack = []

    def clear(self):
        """Discard all replay points."""
        self.stack = []

    def push(self, snapshot):
        """Record one replay point."""
        self.stack.append(snapshot)

    def pop(self):
        """Remove and return the newest replay point, or None."""
        if not self.stack:
            return None
        return self.stack.pop()

    def depth(self):
        """Number of available rollback steps."""
        return len(self.stack)

def capture(state):
    """Copy board identity and every registry record."""
    blocks = []
    for block in state.registry.all():
        blocks.append(Block(block.block_id, block.kind, block.rot,
                            block.row, block.col, block.status))
    return {"level": state.level, "rows": state.rows,
            "cols": state.cols, "blocks": blocks}

def restore(state, snapshot):
    """Apply a snapshot back onto the engine state."""
    state.level = snapshot["level"]
    state.rows = snapshot["rows"]
    state.cols = snapshot["cols"]
    state.registry.restore(snapshot["blocks"])

def undo(state, args):
    """Pop up to the requested number of snapshots."""
    from lexer import LexError, need_int
    steps = need_int(args, "steps", 1)
    if steps < 1 or steps > 100:
        raise LexError("BOUNDS")
    if state.journal.depth() == 0:
        raise LexError("EMPTY")
    actual = min(steps, state.journal.depth())
    for _ in range(actual):
        snapshot = state.journal.pop()
        restore(state, snapshot)
    return "OK UNDO steps=%d remaining=%d level=%d coverage=%d target=%d" % (
        actual, state.journal.depth(), state.level,
        state.registry.coverage(), state.rows * state.cols)
