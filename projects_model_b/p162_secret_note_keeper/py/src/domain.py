"""Immutable note entities, validation ranges and deterministic obfuscation."""

from dataclasses import dataclass, replace

MIN_ID = 1
MAX_ID = 99999999
MIN_PRIORITY = 0
MAX_PRIORITY = 100
MIN_STEPS = 1
MAX_STEPS = 1000
MAX_NOTEBOOK = 16
MAX_TITLE = 24
MAX_BODY = 40
SORTS = ("id", "priority", "title")


@dataclass(frozen=True)
class Note:
    """A stored note; body is kept in plain form internally."""
    id: int
    notebook: str
    title: str
    body: str
    priority: int
    rev: int


def note_fields_ok(notebook, title, body, priority):
    """Check user-visible field lengths and integer priority bounds."""
    return (len(notebook) <= MAX_NOTEBOOK and len(title) <= MAX_TITLE
            and len(body) <= MAX_BODY and MIN_PRIORITY <= priority <= MAX_PRIORITY)


def make_note(note_id, notebook, title, body, priority):
    """Build a fresh revision-one entity after range checks."""
    if not MIN_ID <= note_id <= MAX_ID:
        return None
    if notebook == "*" or not note_fields_ok(notebook, title, body, priority):
        return None
    return Note(note_id, notebook, title, body, priority, 1)


def edited_note(previous, title, body, priority):
    """Derive the next revision while preserving identity and notebook."""
    if not note_fields_ok(previous.notebook, title, body, priority):
        return None
    return replace(previous, title=title, body=body, priority=priority,
                   rev=previous.rev + 1)


def cipher_body(body):
    """Apply the fixed letter/digit shifts used by the keeper."""
    out = []
    for ch in body:
        code = ord(ch)
        if "a" <= ch <= "z":
            out.append(chr((code - 97 + 13) % 26 + 97))
        elif "A" <= ch <= "Z":
            out.append(chr((code - 65 + 13) % 26 + 65))
        elif "0" <= ch <= "9":
            out.append(chr((code - 48 + 5) % 10 + 48))
        else:
            out.append(ch)
    return "".join(out)


def cipher_checksum(body):
    """Sum the byte values of the rendered cipher text."""
    return sum(ord(ch) for ch in cipher_body(body))
