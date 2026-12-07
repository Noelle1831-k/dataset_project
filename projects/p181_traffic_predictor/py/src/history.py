"""Undo stack holding typed inverse actions."""

from parser import MAX_HISTORY
from store import snapshot, restore, build_segment


class Action:
    def __init__(self, kind, sid, snap=None, hour=-1, prev=None):
        self.kind = kind
        self.sid = sid
        self.snap = snap
        self.hour = hour
        self.prev = prev


class History:
    def __init__(self):
        self.stack = []
        self.pushes = 0

    def depth(self):
        return len(self.stack)

    def record(self, kind, sid, snap=None, hour=-1, prev=None):
        if len(self.stack) >= MAX_HISTORY:
            self.stack.pop(0)
        self.stack.append(Action(kind, sid, snap, hour, prev))
        self.pushes += 1

    def record_add(self, sid):
        self.record("ADD", sid)

    def record_del(self, seg):
        self.record("DEL", seg.sid, snapshot(seg))

    def record_obs(self, sid, hour, prev):
        self.record("OBS", sid, None, hour, prev)

    def undo(self, store):
        if len(self.stack) == 0:
            return None
        action = self.stack.pop()
        if action.kind == "ADD":
            store.remove(action.sid)
            return action.kind
        if action.kind == "DEL":
            seg = build_segment(action.sid, action.snap)
            store.add(seg)
            return action.kind
        seg = store.get(action.sid)
        if seg is None:
            return None
        if action.prev is None:
            seg.clear(action.hour)
        else:
            seg.put(action.hour, action.prev[0], action.prev[1], action.prev[2])
        return action.kind
