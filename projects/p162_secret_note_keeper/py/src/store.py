"""In-memory vault: notebooks, notes and the reversible printable cipher."""

PRINT_BASE = 32
PRINT_SPAN = 95


class Book:
    def __init__(self, bid, name, seq):
        self.bid = bid
        self.name = name
        self.seq = seq


class Note:
    def __init__(self, nid, book, prio, body, seq):
        self.nid = nid
        self.book = book
        self.prio = prio
        self.body = body
        self.rev = 0
        self.seq = seq
        self.deleted = False

    def size(self):
        return len(self.body)


class Vault:
    def __init__(self):
        self.books = {}
        self.notes = {}
        self.book_seq = 0
        self.note_seq = 0
        self.undo_stack = []

    def add_book(self, bid, name):
        self.book_seq += 1
        self.books[bid] = Book(bid, name, self.book_seq)
        return self.books[bid]

    def add_note(self, nid, bid, prio, plain):
        self.note_seq += 1
        cipher = scramble(plain, bid, nid)
        note = Note(nid, bid, prio, cipher, self.note_seq)
        self.notes[nid] = note
        return note

    def drop_book(self, bid):
        """Remove a notebook and every note whose id lives inside it."""
        doomed = []
        for nid in self.notes:
            if self.notes[nid].book == bid:
                doomed.append(nid)
        for nid in doomed:
            del self.notes[nid]
        if bid in self.books:
            del self.books[bid]
        return len(doomed)

    def active_notes(self):
        return [n for n in self.notes.values() if not n.deleted]

    def active_count(self):
        total = 0
        for note in self.notes.values():
            if not note.deleted:
                total += 1
        return total

    def book_active_count(self, bid):
        total = 0
        for note in self.notes.values():
            if note.book == bid and not note.deleted:
                total += 1
        return total

    def seq_of_book(self, bid):
        book = self.books.get(bid)
        if book is None:
            return 0
        return book.seq


def note_key(bid, nid):
    """Small deterministic shift derived from both identifiers."""
    total = 0
    for ch in bid:
        total += ord(ch) * 3
    for ch in nid:
        total += ord(ch) * 5
    return total % PRINT_SPAN


def scramble(plain, bid, nid):
    """Rotate each character forward inside the printable ASCII window."""
    base = note_key(bid, nid)
    out = []
    for i in range(len(plain)):
        delta = (base + i * 7) % PRINT_SPAN
        code = (ord(plain[i]) - PRINT_BASE + delta) % PRINT_SPAN + PRINT_BASE
        out.append(chr(code))
    return "".join(out)


def unscramble(cipher, bid, nid):
    """Exact inverse of scramble; every shift is applied in reverse."""
    base = note_key(bid, nid)
    out = []
    for i in range(len(cipher)):
        delta = (base + i * 7) % PRINT_SPAN
        code = (ord(cipher[i]) - PRINT_BASE - delta) % PRINT_SPAN + PRINT_BASE
        out.append(chr(code))
    return "".join(out)
