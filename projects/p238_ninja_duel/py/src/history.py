import store as st


class History:
    def __init__(self):
        self.stack = []

    def record(self, store):
        if len(self.stack) >= st.HISTORY_DEPTH:
            del self.stack[0]
        self.stack.append(store.snapshot())

    def undo(self, store):
        if not self.stack:
            return False
        snap = self.stack.pop()
        store.restore(snap)
        return True

    def depth(self):
        return len(self.stack)

    def clear(self):
        self.stack = []


def handle_undo(store, hist):
    if not hist.undo(store):
        return "ERR UNDO_EMPTY"
    return "OK UNDO %d" % hist.depth()
