"""Bounded undo log storing inverse operations for mutation replay."""

from store import ACTIVE, effective_duration

LOG_LIMIT = 4096


class UndoLog:
    def __init__(self):
        self.records = []

    def push(self, kind, tid, prev_a, prev_b):
        if len(self.records) >= LOG_LIMIT:
            self.records.pop(0)
        self.records.append([kind, tid, prev_a, prev_b])

    def depth(self):
        return len(self.records)

    def undo(self, store):
        if not self.records:
            return "ERR EMPTY"
        kind, tid, prev_a, prev_b = self.records.pop()
        track = store.tracks.get(tid)
        if track is None:
            return "ERR NOENT"
        if kind == "load":
            if track.cues:
                track.cues.clear()
            track.state = 0
        elif kind == "cue":
            if not track.cues:
                return "ERR EMPTY"
            track.cues.pop()
        elif kind == "shift":
            track.offset = prev_a
        elif kind == "drift":
            track.bp = prev_b
        elif kind == "drop":
            track.state = ACTIVE
        else:
            return "ERR ARGS"
        return "OK " + str(len(self.records))


def undo_count(store):
    seen = 0
    for tid in store.order:
        track = store.tracks[tid]
        if track.state == ACTIVE:
            seen += 1
    return seen


def replay_duration(store, tid):
    track = store.find(tid)
    if track is None:
        return 0
    total = 0
    for cue in track.cues:
        total += effective_duration(track, cue)
    return total
