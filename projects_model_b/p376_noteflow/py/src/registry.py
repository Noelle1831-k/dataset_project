"""Indexed note repository and active-link helpers."""

from domain import FlowError


class Registry:
    """Stores notes by identifier plus directed flow edges by endpoint pair."""

    def __init__(self):
        self.notes = {}
        self.links = {}

    def get_any(self, ident):
        return self.notes.get(ident)

    def get_active(self, ident):
        note = self.notes.get(ident)
        if note is None or not note.active:
            return None
        return note

    def add(self, note):
        if note.ident in self.notes:
            raise FlowError("EXISTS")
        self.notes[note.ident] = note

    def active_notes(self):
        rows = []
        for note in self.notes.values():
            if note.active:
                rows.append(note)
        return rows

    def active_count(self):
        total = 0
        for note in self.notes.values():
            if note.active:
                total += 1
        return total

    def add_link(self, source, target):
        key = (source, target)
        if key in self.links:
            raise FlowError("LINK_EXISTS")
        self.links[key] = True

    def has_link(self, source, target):
        return (source, target) in self.links

    def degrees(self, ident):
        outgoing = 0
        incoming = 0
        for (source, target) in self.links:
            if source == ident and self.get_active(target) is not None:
                outgoing += 1
            if target == ident and self.get_active(source) is not None:
                incoming += 1
        return outgoing, incoming

    def linked(self, ident):
        outgoing, incoming = self.degrees(ident)
        return outgoing + incoming > 0

    def snapshot(self):
        clone = Registry()
        for ident, note in self.notes.items():
            clone.notes[ident] = note.copy()
        clone.links = dict(self.links)
        return clone
