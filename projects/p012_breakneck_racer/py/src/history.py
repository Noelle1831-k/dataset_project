"""Snapshot capture and LIFO undo stack for Breakneck Racer."""

from store import Car, Track, Race, RaceCar

STACK_LIMIT = 64


def snapshot(store):
    """Deep copy the mutable state into a plain tuple snapshot."""
    cars = {}
    for key in store.cars:
        c = store.cars[key]
        cars[key] = Car(c.cid, c.speed, c.accel, c.handling, c.mass, c.owner)
    tracks = {}
    for key in store.tracks:
        t = store.tracks[key]
        tracks[key] = Track(t.tid, t.length, t.grip, t.corners)
    races = {}
    for key in store.races:
        r = store.races[key]
        entries = []
        for rc in r.cars:
            copy = RaceCar(rc.cid)
            copy.progress = rc.progress
            copy.damage = rc.damage
            copy.finished = rc.finished
            entries.append(copy)
        races[key] = Race(r.rid, r.track, entries)
        races[key].tick = r.tick
    return {
        "capacity": store.capacity,
        "cars": cars,
        "tracks": tracks,
        "races": races,
    }


def restore(store, snap):
    """Install a snapshot back into the live store object."""
    store.capacity = snap["capacity"]
    store.cars = snap["cars"]
    store.tracks = snap["tracks"]
    store.races = snap["races"]


class History:
    """Bounded stack of snapshots used by the UNDO command."""

    def __init__(self):
        self.stack = []

    def clear(self):
        self.stack = []

    def push(self, snap):
        if len(self.stack) >= STACK_LIMIT:
            self.stack.pop(0)
        self.stack.append(snap)

    def depth(self):
        return len(self.stack)

    def undo(self, store, want):
        """Roll back up to want snapshots, returning how many were applied."""
        done = 0
        while done < want and self.stack:
            snap = self.stack.pop()
            restore(store, snap)
            done += 1
        return done
