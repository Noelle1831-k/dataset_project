"""Indexed notebook and note repository with aggregate counters."""

from domain import Notebook, Note


class Registry:
    """Owns both identity maps plus the monotonic counters."""

    def __init__(self):
        self.notebooks = {}
        self.notes = {}
        self.names = {}
        self.next_nb = 1
        self.next_note = 1
        self.rev = 0

    def touch(self):
        """Advance the global mutation revision."""
        self.rev += 1
        return self.rev

    def name_taken(self, name):
        return name in self.names

    def add_notebook(self, name, visibility):
        nb = Notebook(self.next_nb, name, visibility)
        self.next_nb += 1
        self.notebooks[nb.id] = nb
        self.names[name] = nb.id
        return nb

    def notebook(self, nb_id):
        return self.notebooks.get(nb_id)

    def add_note(self, nb_id, title, tags, words, pinned):
        note = Note(self.next_note, nb_id, title, tags, words, pinned, 1)
        self.next_note += 1
        self.notes[note.id] = note
        self.notebooks[nb_id].notes.append(note.id)
        return note

    def note(self, note_id):
        return self.notes.get(note_id)

    def notes_in(self, nb_id):
        """Live notes of one notebook, ordered by identifier."""
        nb = self.notebooks.get(nb_id)
        if nb is None:
            return []
        rows = []
        for note_id in sorted(nb.notes):
            note = self.notes.get(note_id)
            if note is not None:
                rows.append(note)
        return rows

    def live_notes(self):
        return [self.notes[key] for key in sorted(self.notes.keys())]

    def delete_note(self, note_id):
        note = self.notes.pop(note_id, None)
        if note is None:
            return None
        nb = self.notebooks.get(note.nb)
        if nb is not None and note_id in nb.notes:
            nb.notes.remove(note_id)
        return note

    def restore_note(self, note):
        """Re-insert a snapshot and rebuild the notebook link."""
        self.notes[note.id] = note
        nb = self.notebooks.get(note.nb)
        if nb is not None and note.id not in nb.notes:
            nb.notes.append(note.id)
            nb.notes.sort()

    def drop_notebook(self, nb_id):
        nbs = self.notebooks.pop(nb_id, None)
        if nbs is None:
            return
        for note_id in list(nbs.notes):
            self.notes.pop(note_id, None)

    def totals(self, notes=None):
        rows = self.live_notes() if notes is None else notes
        total = 0
        for note in rows:
            total += note.words
        return len(rows), total
