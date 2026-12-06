"""Entity containers, indexing and capacity rules for BookNote."""

MAX_BOOKS = 512
MAX_NOTES = 4096
MAX_HISTORY = 8192
MAX_UNDO = 1000


class Book:
    __slots__ = ("bid", "title", "author", "pages", "category")

    def __init__(self, bid, title, author, pages, category):
        self.bid = bid
        self.title = title
        self.author = author
        self.pages = pages
        self.category = category


class Note:
    __slots__ = ("nid", "bid", "chapter", "kind", "words", "tag")

    def __init__(self, nid, bid, chapter, kind, words, tag):
        self.nid = nid
        self.bid = bid
        self.chapter = chapter
        self.kind = kind
        self.words = words
        self.tag = tag

    def copy(self):
        return Note(self.nid, self.bid, self.chapter, self.kind, self.words, self.tag)


class Store:
    def __init__(self):
        self.books = {}
        self.notes = {}
        self.book_order = []
        self.note_order = []
        self.history = []

    def book_count(self):
        return len(self.books)

    def note_count(self):
        return len(self.notes)

    def get_book(self, bid):
        return self.books.get(bid)

    def get_note(self, nid):
        return self.notes.get(nid)

    def add_book(self, book):
        self.books[book.bid] = book
        self.book_order.append(book.bid)

    def add_note(self, note):
        self.notes[note.nid] = note
        self.note_order.append(note.nid)

    def drop_note(self, nid):
        note = self.notes.pop(nid, None)
        if note is None:
            return None
        self.note_order.remove(nid)
        return note

    def drop_book(self, bid):
        book = self.books.pop(bid, None)
        if book is None:
            return None
        self.book_order.remove(bid)
        return book

    def notes_of(self, bid):
        found = []
        for nid in self.note_order:
            note = self.notes[nid]
            if note.bid == bid:
                found.append(note)
        return found
