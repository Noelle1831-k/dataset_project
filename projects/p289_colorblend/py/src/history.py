MAX_HISTORY = 128


class History:
    def __init__(self):
        self.frames = []

    def push(self, snapshot):
        if len(self.frames) >= MAX_HISTORY:
            self.frames.pop(0)
        self.frames.append(snapshot)

    def undo(self, store):
        if len(self.frames) == 0:
            return -1
        snapshot = self.frames.pop()
        store.restore(snapshot)
        return len(self.frames)

    def clear(self):
        self.frames = []

    def depth(self):
        return len(self.frames)


def undo_last(store, history):
    remaining = history.undo(store)
    if remaining < 0:
        return "ERR EMPTY"
    return "OK UNDO %d" % remaining
