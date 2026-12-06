"""Action history: bounded snapshot stack with inverse-state replay."""

from store import Store


class History:
    """Fixed-depth stack of (operation label, full store snapshot)."""

    def __init__(self, limit=40):
        self.frames = []
        self.limit = limit

    def record(self, label, store):
        saved = store.snapshot()
        self.frames.append((label, saved))
        while len(self.frames) > self.limit:
            self.frames.pop(0)

    def undo(self, store):
        if not self.frames:
            raise UndoEmpty()
        label, saved = self.frames.pop()
        store.restore(saved)
        return label


class UndoEmpty(Exception):
    """Raised when UNDO runs out of recorded frames."""

    def __init__(self):
        super().__init__("ERR EMPTY")

    @property
    def code(self):
        return "ERR EMPTY"
