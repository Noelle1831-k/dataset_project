"""Deterministic scoring and top-K ranking with explicit tie-breaking."""

import parser
import store


def note_score(vault, note):
    """Priority dominates; length, revisions and notebook age refine the score."""
    return note.prio * 1000 + len(note.body) * 2 + note.rev * 11 + vault.seq_of_book(note.book) * 5


def sort_key(vault, note):
    return (-note_score(vault, note), note.nid)


def sorted_notes(vault, notes):
    """Score descending, then identifier ascending on ties."""
    return sorted(notes, key=lambda item: sort_key(vault, item))


def format_row(vault, note):
    plain = store.unscramble(note.body, note.book, note.nid)
    return "N %s %s %d %d %d %d %s" % (
        note.nid,
        note.book,
        note.prio,
        note.rev,
        note.size(),
        note_score(vault, note),
        plain,
    )


def op_rank(vault, tokens):
    """RANK <k> prints at most k active notes, best first."""
    if len(tokens) != 2:
        return ["ERR ARG"]
    k = parser.parse_rank(tokens[1])
    if k is None:
        return ["ERR RANGE"]
    ranked = sorted_notes(vault, vault.active_notes())
    taken = min(k, len(ranked))
    lines = ["RANKED %d %d" % (k, taken)]
    i = 0
    while i < taken:
        lines.append(format_row(vault, ranked[i]))
        i += 1
    return lines
