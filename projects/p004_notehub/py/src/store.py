"""Core note container and deterministic indexing helpers."""

from parser import LANGS


class Note:
    def __init__(self, ident, title, lang, topic, score, lines):
        self.id = ident
        self.title = title
        self.lang = lang
        self.topic = topic
        self.score = score
        self.lines = lines

    def render(self):
        return f"NOTE {self.id} {self.title} {self.lang} {self.topic} {self.score} {self.lines}"


class Store:
    def __init__(self, capacity=1000):
        self.notes = {}
        self.capacity = capacity

    def has(self, ident):
        return ident in self.notes

    def get(self, ident):
        return self.notes.get(ident)

    def count(self):
        return len(self.notes)

    def add(self, note):
        if self.has(note.id):
            return "EXISTS"
        if len(self.notes) >= self.capacity:
            return "CAPACITY"
        self.notes[note.id] = note
        return None

    def remove(self, ident):
        if not self.has(ident):
            return None
        return self.notes.pop(ident)

    def ordered(self):
        """Stable id order; later ranking applies its own multi-key order."""
        return [self.notes[key] for key in sorted(self.notes.keys())]

    def language_counts(self):
        counts = {}
        for lang in LANGS:
            counts[lang] = 0
        for note in self.notes.values():
            if note.lang in counts:
                counts[note.lang] += 1
        return counts
