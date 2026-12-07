"""Core entity container, index lookup and capacity bookkeeping."""

from parser import MAX_ENTRIES, MAX_HISTORY


class Entry:
    """One logged performance record."""

    __slots__ = ("sid", "sport", "game", "score", "minutes", "stat", "seq")

    def __init__(self, sid, sport, game, score, minutes, stat, seq):
        self.sid = sid
        self.sport = sport
        self.game = game
        self.score = score
        self.minutes = minutes
        self.stat = stat
        self.seq = seq

    def copy(self):
        return Entry(self.sid, self.sport, self.game,
                     self.score, self.minutes, self.stat, self.seq)


class Tracker:
    """Holds live entries plus the bounded undo log."""

    def __init__(self):
        self.entries = {}
        self.hist = []
        self.seq = 0

    def count(self):
        return len(self.entries)

    def get(self, sid):
        return self.entries.get(sid)

    def next_seq(self):
        self.seq += 1
        return self.seq

    def put(self, entry):
        self.entries[entry.sid] = entry

    def drop(self, sid):
        if sid in self.entries:
            del self.entries[sid]

    def is_full(self):
        return len(self.entries) >= MAX_ENTRIES

    def scan(self):
        return list(self.entries.values())

    def snapshot(self):
        snap = {}
        for sid in self.entries:
            snap[sid] = self.entries[sid].copy()
        return snap

    def restore(self, snap):
        self.entries = {}
        for sid in snap:
            self.entries[sid] = snap[sid].copy()

    def clear(self):
        self.entries = {}
        self.hist = []
        self.seq = 0


def new_tracker():
    return Tracker()


def push_history(tracker, record):
    """Append an undo record, evicting the oldest beyond capacity."""
    tracker.hist.append(record)
    while len(tracker.hist) > MAX_HISTORY:
        del tracker.hist[0]
