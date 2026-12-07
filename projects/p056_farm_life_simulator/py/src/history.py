MAX_HISTORY = 20


class History:
    def __init__(self):
        self.items = []

    def push_state(self, state):
        self.items.append(state)
        if len(self.items) > MAX_HISTORY:
            self.items = self.items[1:]

    def undo(self, farm):
        if not self.items:
            return False
        state = self.items.pop()
        farm.restore(state)
        return True

    def depth(self):
        return len(self.items)

    def clear(self):
        self.items = []

    def label(self, index):
        if index < 0 or index >= len(self.items):
            return "NONE"
        return "SNAP%d" % (index + 1)


def record(before, after):
    if before == after:
        return 0
    return 1
