"""Core notebook storage with ordered adjacency lists."""

MAX_NOTES = 200
MAX_LINKS = 4000
MAX_TEXT = 32


class Note:
    def __init__(self, note_id, title, tag, score):
        self.id = note_id
        self.title = title
        self.tag = tag
        self.score = score
        self.nbrs = []


class Store:
    def __init__(self):
        self.notes = []
        self.link_count = 0

    def find(self, note_id):
        for note in self.notes:
            if note.id == note_id:
                return note
        return None

    def size(self):
        return len(self.notes)

    def add_note(self, note_id, title, tag, score):
        if len(self.notes) >= MAX_NOTES:
            return False
        self.notes.append(Note(note_id, title, tag, score))
        return True

    def remove_note(self, note_id):
        note = self.find(note_id)
        if note is None:
            return None
        removed = list(note.nbrs)
        for other_id in removed:
            other = self.find(other_id)
            if other is not None and note_id in other.nbrs:
                other.nbrs.remove(note_id)
        self.link_count -= len(removed)
        self.notes.remove(note)
        return removed

    def has_link(self, first, second):
        one = self.find(first)
        return one is not None and second in one.nbrs

    def add_link(self, first, second):
        if first == second or self.link_count >= MAX_LINKS:
            return False
        one = self.find(first)
        two = self.find(second)
        if one is None or two is None or second in one.nbrs:
            return False
        one.nbrs.append(second)
        one.nbrs.sort()
        two.nbrs.append(first)
        two.nbrs.sort()
        self.link_count += 1
        return True

    def remove_link(self, first, second):
        one = self.find(first)
        two = self.find(second)
        if one is None or two is None or second not in one.nbrs:
            return False
        one.nbrs.remove(second)
        two.nbrs.remove(first)
        self.link_count -= 1
        return True

    def degree(self, note_id):
        note = self.find(note_id)
        return 0 if note is None else len(note.nbrs)

    def all_notes(self):
        return list(self.notes)
