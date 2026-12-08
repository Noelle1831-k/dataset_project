"""Undo journal: bounded structural snapshots per track."""
from domain import Note, Track

MAX_SNAPSHOTS = 128


def clone_track(track):
    """Deep-copy mutable note state while preserving identity."""
    notes = [Note(note.name, note.midi, note.dur, note.vel)
             for note in track.notes]
    return Track(track.ident, track.style, track.instrument,
                 track.tempo, notes)


class Journal:
    """A stack of pre-mutation snapshots, keyed by stable track id."""

    def __init__(self):
        self._stacks = {}
        self._captures = 0

    def capture(self, track):
        stack = self._stacks.setdefault(track.ident, [])
        if len(stack) >= MAX_SNAPSHOTS:
            del stack[0]
        stack.append(clone_track(track))
        self._captures += 1

    def can_rollback(self, ident):
        return bool(self._stacks.get(ident))

    def rollback(self, ident):
        stack = self._stacks.get(ident, [])
        if not stack:
            return None
        restored = stack.pop()
        self._captures += 1
        return restored

    def depth(self, ident):
        return len(self._stacks.get(ident, []))

    def total_captures(self):
        return self._captures

    def clear_track(self, ident):
        self._stacks.pop(ident, None)
