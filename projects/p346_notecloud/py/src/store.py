"""In-memory notebook and note containers with deterministic lookup."""

MAX_NOTEBOOKS = 50
MAX_NOTES = 1024
MAX_HISTORY = 1024


class Notebook:
    __slots__ = ("nb_id", "name", "capacity", "note_count")

    def __init__(self, nb_id, name, capacity):
        self.nb_id = nb_id
        self.name = name
        self.capacity = capacity
        self.note_count = 0


class Note:
    __slots__ = ("note_id", "nb_id", "title", "body_len", "score", "tags", "synced", "alive")

    def __init__(self, note_id, nb_id, title, body_len, score, tags, synced):
        self.note_id = note_id
        self.nb_id = nb_id
        self.title = title
        self.body_len = body_len
        self.score = score
        self.tags = list(tags)
        self.synced = synced
        self.alive = True

    def clone(self):
        copy = Note(self.note_id, self.nb_id, self.title, self.body_len,
                    self.score, self.tags, self.synced)
        copy.alive = self.alive
        return copy


class Store:
    def __init__(self):
        self.notebooks = {}
        self.notes = {}
        self.rev = 0

    def add_notebook(self, notebook):
        self.notebooks[notebook.nb_id] = notebook

    def get_notebook(self, nb_id):
        return self.notebooks.get(nb_id)

    def note_count(self):
        return len(self.notes)

    def has_note(self, note_id):
        return note_id in self.notes

    def get_note(self, note_id):
        note = self.notes.get(note_id)
        if note is None or not note.alive:
            return None
        return note

    def add_note(self, note):
        self.notes[note.note_id] = note
        notebook = self.notebooks[note.nb_id]
        notebook.note_count += 1

    def remove_note(self, note_id):
        note = self.notes[note_id]
        if not note.alive:
            return None
        note.alive = False
        notebook = self.notebooks[note.nb_id]
        notebook.note_count -= 1
        return note

    def restore_note(self, note):
        note.alive = True
        self.notes[note.note_id] = note
        notebook = self.notebooks[note.nb_id]
        notebook.note_count += 1

    def restore_fields(self, note, snap):
        note.body_len = snap.body_len
        note.score = snap.score
        note.tags = list(snap.tags)
        note.synced = snap.synced

    def alive_notes(self):
        result = []
        for note in self.notes.values():
            if note.alive:
                result.append(note)
        return result

    def notes_in(self, nb_id):
        result = []
        for note in self.alive_notes():
            if note.nb_id == nb_id:
                result.append(note)
        return result

    def total_bytes(self):
        total = 0
        for note in self.alive_notes():
            total += note.body_len
        return total
