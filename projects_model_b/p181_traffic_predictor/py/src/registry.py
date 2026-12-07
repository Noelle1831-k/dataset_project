"""Indexed segment repository with deterministic aggregate helpers."""
from domain import clone_segment


class Registry:
    def __init__(self):
        self._items = {}

    def add(self, segment):
        if segment.sid in self._items:
            return False
        self._items[segment.sid] = segment
        return True

    def lookup(self, sid):
        return self._items.get(sid)

    def remove(self, sid):
        return self._items.pop(sid, None)

    def count(self):
        return len(self._items)

    def segments(self):
        return [self._items[sid] for sid in sorted(self._items)]

    def open_segments(self):
        return [seg for seg in self.segments() if seg.status == "OPEN"]

    def in_corridor(self, corridor):
        return [seg for seg in self.segments() if seg.corridor == corridor]

    def open_count(self):
        total = 0
        for seg in self._items.values():
            if seg.status == "OPEN":
                total += 1
        return total

    def snapshot(self):
        return [clone_segment(seg) for seg in self.segments()]

    def restore(self, items):
        self._items = {seg.sid: clone_segment(seg) for seg in items}
