"""Indexed stroke repository with stable insertion sequencing and snapshots."""

from domain import BRUSHES, clone_stroke


class Repository:
    """Owns the live stroke map and allocates monotonic sequence numbers."""

    def __init__(self):
        self._rows = {}
        self._next_sequence = 0

    def count(self):
        return len(self._rows)

    def contains(self, ident):
        return ident in self._rows

    def get(self, ident):
        return self._rows.get(ident)

    def add(self, stroke):
        if stroke is None or stroke.ident in self._rows:
            return None
        stroke.sequence = self._next_sequence
        self._next_sequence += 1
        self._rows[stroke.ident] = stroke
        return stroke

    def replace(self, stroke):
        if stroke is None or stroke.ident not in self._rows:
            return None
        self._rows[stroke.ident] = stroke
        return stroke

    def remove(self, ident):
        if ident not in self._rows:
            return None
        return self._rows.pop(ident)

    def values(self):
        return list(self._rows.values())

    def snapshot(self):
        rows = sorted(self._rows.values(), key=lambda row: row.sequence)
        return [clone_stroke(row) for row in rows]

    def restore(self, rows):
        self._rows = {}
        highest = -1
        for row in rows:
            copy = clone_stroke(row)
            self._rows[copy.ident] = copy
            highest = max(highest, copy.sequence)
        self._next_sequence = highest + 1

    def count_by_brush(self):
        totals = {brush: 0 for brush in BRUSHES}
        for row in self._rows.values():
            totals[row.brush] += 1
        return totals

    def next_sequence(self):
        return self._next_sequence
