"""Book and note entities with invariant-preserving builders."""
from dataclasses import dataclass

from lexer import CommandError, parse_int, require, validate_id, validate_word, within

KINDS = ("note", "highlight")


@dataclass
class Book:
    id: str
    title: str
    author: str
    topic: str
    pages: int


@dataclass
class Note:
    id: str
    book: str
    chapter: int
    kind: str
    text: str
    weight: int


def clone_book(book):
    return None if book is None else Book(book.id, book.title, book.author, book.topic, book.pages)


def clone_note(note):
    return None if note is None else Note(note.id, note.book, note.chapter, note.kind, note.text, note.weight)


def build_book(args):
    """Construct a validated book registration."""
    book_id = validate_id(require(args, "id"), "B")
    title = validate_word(args, "title")
    author = validate_word(args, "author")
    topic = validate_word(args, "topic", "general", 32)
    pages = within(parse_int(require(args, "pages")), 1, 5000)
    return Book(book_id, title, author, topic, pages)


def build_note(args, book):
    """Construct a validated note and enforce chapter containment."""
    note_id = validate_id(require(args, "id"), "N")
    chapter = within(parse_int(require(args, "chapter")), 1, book.pages)
    text = validate_word(args, "text", limit=120)
    kind = args.get("kind", "note").lower()
    if kind not in KINDS:
        raise CommandError("ARG")
    weight = within(parse_int(args.get("weight", "3")), 1, 5)
    return Note(note_id, book.id, chapter, kind, text, weight)


def note_chars(note):
    return len(note.text)


def note_score(note):
    return note.weight * note_chars(note)
