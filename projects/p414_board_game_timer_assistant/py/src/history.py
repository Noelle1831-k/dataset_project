class History:
    def __init__(self):
        self.stack = []
        self.limit = 128

    def clear(self):
        self.stack = []

    def depth(self):
        return len(self.stack)

    def push(self, label, snapshot):
        if len(self.stack) >= self.limit:
            self.stack.pop(0)
        self.stack.append((label, snapshot))

    def undo(self, state):
        if len(self.stack) == 0:
            return None
        label, snapshot = self.stack.pop()
        state.restore(snapshot)
        return label


def do_undo(state, history, args):
    if len(args) != 0:
        return "ERR ARGS"
    label = history.undo(state)
    if label is None:
        return "ERR NO_UNDO"
    return "OK UNDO " + label
