"""Stateful BookNote commands and mutation policy."""
from domain import KINDS, build_book, build_note, clone_book, clone_note, note_chars
from lexer import CommandError, parse_int, require, validate_id, validate_word, within

BOOK_FIELDS = {"title", "author", "topic", "pages"}
NOTE_FIELDS = {"text", "chapter", "kind", "weight"}


def no_unknown(args, allowed):
    extra = set(args) - allowed
    if extra:
        raise CommandError("ARG")


class OperationEngine:
    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def _reserve(self):
        if self.journal.full():
            raise CommandError("RANGE")

    def register(self, args):
        no_unknown(args, {"id", "title", "author", "pages", "topic"})
        book = build_book(args)
        if self.registry.find_book(book.id) is not None:
            raise CommandError("EXISTS")
        self._reserve()
        self.journal.record("book_add", book=book)
        self.registry.add_book(book)
        return [f"OK REGISTER id={book.id} pages={book.pages}"]

    def add_note(self, args):
        no_unknown(args, {"id", "book", "chapter", "text", "kind", "weight"})
        raw_book = validate_id(require(args, "book"), "B")
        book = self.registry.find_book(raw_book)
        if book is None:
            raise CommandError("NO_BOOK")
        note = build_note(args, book)
        if self.registry.find_note(note.id) is not None:
            raise CommandError("EXISTS")
        self._reserve()
        self.journal.record("note_add", note=note)
        self.registry.add_note(note)
        return [f"OK NOTE id={note.id} book={note.book} chapter={note.chapter} chars={note_chars(note)} weight={note.weight}"]

    def update(self, args):
        raw_id = require(args, "id")
        if raw_id.startswith("B"):
            return self._update_book(validate_id(raw_id, "B"), args)
        if raw_id.startswith("N"):
            return self._update_note(validate_id(raw_id, "N"), args)
        raise CommandError("ARG")

    def _update_book(self, book_id, args):
        no_unknown(args, {"id"} | BOOK_FIELDS)
        if set(args) & NOTE_FIELDS:
            raise CommandError("ARG")
        if not set(args) & BOOK_FIELDS:
            raise CommandError("ARG")
        old = self.registry.find_book(book_id)
        if old is None:
            raise CommandError("NOT_FOUND")
        new = clone_book(old)
        if "title" in args:
            new.title = validate_word(args, "title")
        if "author" in args:
            new.author = validate_word(args, "author")
        if "topic" in args:
            new.topic = validate_word(args, "topic", limit=32)
        if "pages" in args:
            new.pages = within(parse_int(args["pages"]), 1, 5000)
        if new.pages < self.registry.max_chapter(book_id):
            raise CommandError("RANGE")
        self._reserve()
        self.journal.record("book_update", book=old)
        self.registry.replace_book(new)
        return [f"OK UPDATE id={book_id} kind=book"]

    def _update_note(self, note_id, args):
        no_unknown(args, {"id"} | NOTE_FIELDS)
        if set(args) & BOOK_FIELDS:
            raise CommandError("ARG")
        if not set(args) & NOTE_FIELDS:
            raise CommandError("ARG")
        old = self.registry.find_note(note_id)
        if old is None:
            raise CommandError("NOT_FOUND")
        book = self.registry.find_book(old.book)
        new = clone_note(old)
        if "text" in args:
            new.text = validate_word(args, "text", limit=120)
        if "chapter" in args:
            new.chapter = within(parse_int(args["chapter"]), 1, book.pages)
        if "kind" in args:
            new.kind = args["kind"].lower()
            if new.kind not in KINDS:
                raise CommandError("ARG")
        if "weight" in args:
            new.weight = within(parse_int(args["weight"]), 1, 5)
        self._reserve()
        self.journal.record("note_update", note=old)
        self.registry.replace_note(new)
        return [f"OK UPDATE id={note_id} kind=note"]

    def remove(self, args):
        no_unknown(args, {"id"})
        raw_id = require(args, "id")
        if raw_id.startswith("B"):
            return self._remove_book(validate_id(raw_id, "B"))
        if raw_id.startswith("N"):
            return self._remove_note(validate_id(raw_id, "N"))
        raise CommandError("ARG")

    def _remove_book(self, book_id):
        book = self.registry.find_book(book_id)
        if book is None:
            raise CommandError("NOT_FOUND")
        if self.registry.notes_for(book_id):
            raise CommandError("HAS_NOTES")
        self._reserve()
        self.journal.record("book_remove", book=book)
        self.registry.drop_book(book_id)
        return [f"OK REMOVE id={book_id} kind=book"]

    def _remove_note(self, note_id):
        note = self.registry.find_note(note_id)
        if note is None:
            raise CommandError("NOT_FOUND")
        self._reserve()
        self.journal.record("note_remove", note=note)
        self.registry.drop_note(note_id)
        return [f"OK REMOVE id={note_id} kind=note"]

    def rollback(self, args):
        no_unknown(args, {"steps"})
        steps = within(parse_int(args.get("steps", "1")), 1, 100)
        depth = self.journal.depth()
        if depth == 0:
            raise CommandError("EMPTY_JOURNAL")
        if steps > depth:
            raise CommandError("RANGE")
        self.journal.replay(self.registry, steps)
        books, notes = self.registry.counts()
        return [f"OK ROLLBACK steps={steps} depth={self.journal.depth()} books={books} notes={notes}"]
