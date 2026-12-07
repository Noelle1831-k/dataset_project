"""Stateful domain operations and mutation policy."""
from domain import KINDS, MAX_WORDS, make_book, make_note, parse_tags
from journal import JournalLog
from lexer import InputFault, allow, as_int, as_token, require
from registry import Repository


class OperationEngine:
    """Applies validated commands to a repository and revision counter."""

    def __init__(self, repo=None, journal=None):
        self.repo = repo or Repository()
        self.journal = journal or JournalLog()
        self.rev = 0

    def create(self, args):
        allow(args, "book", "subject", "title")
        book = make_book(require(args, "book"), require(args, "subject"), require(args, "title"))
        if self.repo.find_book(book.book) is not None:
            raise InputFault("DUPLICATE")
        self.journal.record(self.repo)
        self.repo.add_book(book)
        self.rev += 1
        return [f"OK BOOK book={book.book} subject={book.subject} title={book.title} rev={self.rev}"]

    def note(self, args):
        allow(args, "nid", "book", "kind", "words", "tags", "bookmark", "highlight")
        nid = as_token(args, "nid")
        book_id = as_token(args, "book")
        if self.repo.find_book(book_id) is None:
            raise InputFault("NOT_FOUND")
        if self.repo.find_note(nid) is not None:
            raise InputFault("DUPLICATE")
        kind = args.get("kind")
        if kind not in KINDS:
            raise InputFault("BAD_ARG")
        words = as_int(args, "words", None, 0, MAX_WORDS)
        tags = parse_tags(args.get("tags", "-"))
        bookmark = as_int(args, "bookmark", 0, 0, 1)
        highlight = as_int(args, "highlight", 0, 0, 1)
        note = make_note(nid, book_id, kind, words, tags, bookmark, highlight)
        self.journal.record(self.repo)
        self.repo.add_note(note)
        self.rev += 1
        return [f"OK NOTE nid={note.nid} book={note.book} kind={note.kind} words={note.words} rev={self.rev}"]

    def update(self, args):
        allow(args, "nid", "words", "tags", "bookmark", "highlight")
        nid = as_token(args, "nid")
        old = self.repo.find_note(nid)
        if old is None:
            raise InputFault("NOT_FOUND")
        if not any(key in args for key in ("words", "tags", "bookmark", "highlight")):
            raise InputFault("BAD_ARG")
        words = as_int(args, "words", old.words, 0, MAX_WORDS)
        tags = parse_tags(args["tags"]) if "tags" in args else list(old.tags)
        bookmark = as_int(args, "bookmark", old.bookmark, 0, 1)
        highlight = as_int(args, "highlight", old.highlight, 0, 1)
        note = make_note(nid, old.book, old.kind, words, tags, bookmark, highlight)
        self.journal.record(self.repo)
        self.repo.add_note(note)
        self.rev += 1
        text = f"OK UPDATE nid={note.nid} words={note.words} bookmark={note.bookmark} highlight={note.highlight} rev={self.rev}"
        return [text]

    def remove(self, args):
        allow(args, "nid")
        nid = as_token(args, "nid")
        if self.repo.find_note(nid) is None:
            raise InputFault("NOT_FOUND")
        self.journal.record(self.repo)
        self.repo.remove_note(nid)
        self.rev += 1
        return [f"OK REMOVE nid={nid} rev={self.rev}"]

    def rollback(self, args):
        allow(args, "steps")
        steps = as_int(args, "steps", None, 0, 100000)
        reverted = self.journal.rollback(self.repo, steps)
        self.rev += 1
        return [f"OK ROLLBACK reverted={reverted} rev={self.rev}"]
