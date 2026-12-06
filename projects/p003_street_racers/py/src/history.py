"""Undo stack storing whole-race snapshots for exact inverse replay."""

from store import Race

MAX_HISTORY = 128


class History:
    def __init__(self):
        self.stack = []

    def size(self):
        return len(self.stack)

    def clear(self):
        self.stack = []

    def record(self, race):
        self.stack.append(race.snapshot())
        if len(self.stack) > MAX_HISTORY:
            self.stack.pop(0)

    def discard(self):
        if self.stack:
            self.stack.pop()

    def undo(self, race, count):
        popped = 0
        while popped < count and self.stack:
            state = self.stack.pop()
            race.restore(state)
            popped += 1
        return popped


def handle_undo(race, history, parts):
    if not race.initialized:
        return [], "ERR STATE"
    if len(parts) != 2:
        return [], "ERR ARG"
    text = parts[1]
    if not text or len(text) > 4:
        return [], "ERR ARG"
    for ch in text:
        if ch < "0" or ch > "9":
            return [], "ERR ARG"
    count = int(text)
    if count < 1 or count > 100:
        return [], "ERR ARG"
    popped = history.undo(race, count)
    line = "OK UNDO %d %d" % (popped, len(race.cars))
    return [line], None
