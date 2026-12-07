"""Bounded undo stack storing full world snapshots."""

import store

MAX_DEPTH = 64


class Snapshot:
    """Value copy of everything a mutation may touch."""

    def __init__(self, w):
        self.width = w.width
        self.height = w.height
        self.tick = w.tick
        self.score = w.score
        self.kills = w.kills
        self.losses = w.losses
        self.next_pid = w.next_pid
        self.entities = []
        for ent in w.entities:
            self.entities.append(copy_entity(ent))
        self.shots = []
        for shot in w.shots:
            self.shots.append(copy_shot(shot))


def copy_entity(ent):
    """Deep copy one entity, preserving the active flag."""
    clone = store.Entity(ent.eid, ent.kind, ent.x, ent.y, ent.hp, ent.score)
    clone.active = ent.active
    return clone


def copy_shot(shot):
    """Deep copy one projectile."""
    return store.Shot(shot.pid, shot.owner, shot.x, shot.y, shot.dy, shot.power)


class History:
    """Last-in-first-out snapshot buffer with a hard depth cap."""

    def __init__(self):
        self.stack = []

    def push(self, w):
        """Record pre-mutation state, evicting the oldest when full."""
        self.stack.append(Snapshot(w))
        while len(self.stack) > MAX_DEPTH:
            self.stack.pop(0)

    def depth(self):
        """Current number of restorable snapshots."""
        return len(self.stack)

    def clear(self):
        """Discard all snapshots, used by INIT."""
        self.stack = []

    def restore(self, w, snap):
        """Write snapshot fields back into the live world."""
        w.width = snap.width
        w.height = snap.height
        w.tick = snap.tick
        w.score = snap.score
        w.kills = snap.kills
        w.losses = snap.losses
        w.next_pid = snap.next_pid
        w.entities = []
        for ent in snap.entities:
            w.entities.append(copy_entity(ent))
        w.shots = []
        for shot in snap.shots:
            w.shots.append(copy_shot(shot))


def undo(w, hist, n):
    """Roll back at most n snapshots and report how many were applied."""
    if n > hist.depth():
        return "ERR LIMIT"
    applied = 0
    while applied < n and hist.stack:
        snap = hist.stack.pop()
        hist.restore(w, snap)
        applied += 1
    if applied == 0:
        return "ERR LIMIT"
    return "OK UNDO %d" % applied
