"""Undo stack holding full state snapshots for inverse replay."""

HISTORY_LIMIT = 128


class History:
    def __init__(self):
        self.frames = []

    def clear(self):
        self.frames = []

    def record(self, snapshot):
        if len(self.frames) >= HISTORY_LIMIT:
            self.frames.pop(0)
        self.frames.append(snapshot)

    def depth(self):
        return len(self.frames)

    def undo(self, state):
        if len(self.frames) == 0:
            return "ERR E_UNDO"
        snapshot = self.frames.pop()
        state.restore(snapshot)
        return "OK undo day=" + str(state.day) + " bookings=" + str(state.count())

    def last_day(self):
        if len(self.frames) == 0:
            return -1
        return self.frames[-1]["day"]
