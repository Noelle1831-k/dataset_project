"""Undo stack: action recording and inverse replay of committed mutations."""

MAX_ACTIONS = 4096


class Action:
    __slots__ = ("kind", "cid", "tid", "prev_best", "boosted")

    def __init__(self, kind, cid, tid, prev_best=-1, boosted=False):
        self.kind = kind
        self.cid = cid
        self.tid = tid
        self.prev_best = prev_best
        self.boosted = boosted


class UndoStack:
    def __init__(self):
        self.actions = []

    def depth(self):
        return len(self.actions)

    def record(self, action):
        if len(self.actions) >= MAX_ACTIONS:
            self.actions.pop(0)
        self.actions.append(action)

    def rewind(self, store):
        if not self.actions:
            return ["ERR EMPTY_HISTORY"]
        action = self.actions.pop()
        if action.kind == "CAR":
            store.drop_car(action.cid)
            return ["UNDO CAR " + action.cid]
        if action.kind == "TRACK":
            store.drop_track(action.tid)
            return ["UNDO TRACK " + action.tid]
        return self.rewind_lap(store, action)

    def rewind_lap(self, store, action):
        lap = store.pop_lap()
        car = store.find_car(action.cid)
        if lap is None or car is None:
            return ["ERR EMPTY_HISTORY"]
        if car.laps > 0:
            car.laps -= 1
        if lap.boosted:
            car.boosts += 1
        car.best_ms = action.prev_best
        return ["UNDO RUN " + action.cid + " " + action.tid]
