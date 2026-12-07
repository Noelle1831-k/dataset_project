"""State-changing commands and their validation rules."""

from parser import parse_int, text_field
from store import (
    add_book,
    add_reading,
    find_book,
    find_index,
    is_reading,
    make_book,
    remove_index,
    remove_reading,
)
import history


def validate_book_args(tokens):
    """Validate ADD/UPDATE arguments and return a book or an ERR code."""
    if len(tokens) != 7:
        return None, "ERR ARGS"
    book_id = parse_int(tokens[1])
    year = parse_int(tokens[2])
    score = parse_int(tokens[3])
    if book_id is None or year is None or score is None:
        return None, "ERR INT"
    if book_id < 1 or book_id > 999999:
        return None, "ERR RANGE"
    if year < 0 or year > 2100:
        return None, "ERR RANGE"
    if score < 0 or score > 10000:
        return None, "ERR RANGE"
    title = text_field(tokens[4], 80)
    author = text_field(tokens[5], 60)
    summary = text_field(tokens[6], 200)
    if title is None or author is None or summary is None:
        return None, "ERR FIELD"
    return make_book(book_id, year, score, title, author, summary), None


def add_book_command(state, tokens, out):
    """Handle ADD and return True when the mutation succeeded."""
    book, error = validate_book_args(tokens)
    if error:
        out.append(error)
        return False
    if find_book(state, book["id"]) is not None:
        out.append("ERR EXISTS")
        return False
    if not add_book(state, book):
        out.append("ERR CAPACITY")
        return False
    history.record(state, "ADD", book_id=book["id"])
    out.append("OK ADD %d" % book["id"])
    return True


def update_book_command(state, tokens, out):
    """Handle UPDATE, preserving the previous record on the undo stack."""
    book, error = validate_book_args(tokens)
    if error:
        out.append(error)
        return False
    idx = find_index(state, book["id"])
    if idx < 0:
        out.append("ERR NOT_FOUND")
        return False
    old = dict(state["books"][idx])
    state["books"][idx] = book
    history.record(state, "UPDATE", book=old)
    out.append("OK UPDATE %d" % book["id"])
    return True


def delete_book_command(state, tokens, out):
    """Handle DEL, remembering reading-list membership for rollback."""
    if len(tokens) != 2:
        out.append("ERR ARGS")
        return False
    book_id = parse_int(tokens[1])
    if book_id is None:
        out.append("ERR INT")
        return False
    if book_id < 1 or book_id > 999999:
        out.append("ERR RANGE")
        return False
    idx = find_index(state, book_id)
    if idx < 0:
        out.append("ERR NOT_FOUND")
        return False
    old = dict(state["books"][idx])
    was_read = is_reading(state, book_id)
    remove_index(state, idx)
    if was_read:
        remove_reading(state, book_id)
    history.record(state, "DEL", book=old, was_read=was_read)
    out.append("OK DEL %d" % book_id)
    return True


def read_book_command(state, tokens, out):
    """Add an existing book to the reading list."""
    if len(tokens) != 2:
        out.append("ERR ARGS")
        return False
    book_id = parse_int(tokens[1])
    if book_id is None:
        out.append("ERR INT")
        return False
    if find_book(state, book_id) is None:
        out.append("ERR NOT_FOUND")
        return False
    if is_reading(state, book_id):
        out.append("ERR DUP_READ")
        return False
    add_reading(state, book_id)
    history.record(state, "READ", book_id=book_id)
    out.append("OK READ %d" % book_id)
    return True


def drop_book_command(state, tokens, out):
    """Remove a book id from the reading list."""
    if len(tokens) != 2:
        out.append("ERR ARGS")
        return False
    book_id = parse_int(tokens[1])
    if book_id is None:
        out.append("ERR INT")
        return False
    if not remove_reading(state, book_id):
        out.append("ERR NOT_READ")
        return False
    history.record(state, "DROP", book_id=book_id)
    out.append("OK DROP %d" % book_id)
    return True
