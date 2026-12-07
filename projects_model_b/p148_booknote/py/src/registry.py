"""Linear indexed repository for books and notes."""
from domain import Book, Note, clone_book, clone_note


class Registry:
    def __init__(self):
        self.books = []
        self.notes = []
        self.mutations = 0

    def find_book(self, book_id):
        for book in self.books:
            if book.id == book_id:
                return book
        return None

    def find_note(self, note_id):
        for note in self.notes:
            if note.id == note_id:
                return note
        return None

    def notes_for(self, book_id):
        return [note for note in self.notes if note.book == book_id]

    def add_book(self, book):
        self.books.append(clone_book(book))
        self.mutations += 1

    def add_note(self, note):
        self.notes.append(clone_note(note))
        self.mutations += 1

    def replace_book(self, book):
        for index, current in enumerate(self.books):
            if current.id == book.id:
                self.books[index] = clone_book(book)
                self.mutations += 1
                return True
        return False

    def replace_note(self, note):
        for index, current in enumerate(self.notes):
            if current.id == note.id:
                self.notes[index] = clone_note(note)
                self.mutations += 1
                return True
        return False

    def drop_book(self, book_id):
        for index, book in enumerate(self.books):
            if book.id == book_id:
                del self.books[index]
                self.mutations += 1
                return True
        return False

    def drop_note(self, note_id):
        for index, note in enumerate(self.notes):
            if note.id == note_id:
                del self.notes[index]
                self.mutations += 1
                return True
        return False

    def max_chapter(self, book_id):
        return max((note.chapter for note in self.notes if note.book == book_id), default=0)

    def counts(self):
        return len(self.books), len(self.notes)
