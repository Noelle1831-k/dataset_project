"""Filtering scans used by FIND: notebook scope plus plaintext substring match."""

import parser
import ranking
import store


def matches(vault, note, bid, token):
    """A note matches when its book scope and payload both agree."""
    if note.deleted:
        return False
    if bid != "*" and note.book != bid:
        return False
    if token == "-":
        return True
    plain = store.unscramble(note.body, note.book, note.nid)
    return parser.contains(plain, token)


def collect(vault, bid, token):
    hits = []
    for note in vault.notes.values():
        if matches(vault, note, bid, token):
            hits.append(note)
    return ranking.sorted_notes(vault, hits)


def op_find(vault, tokens):
    """FIND <bid|*> <token|-> lists matching notes in ranked order."""
    if len(tokens) != 3:
        return ["ERR ARG"]
    bid = tokens[1]
    token = tokens[2]
    if bid != "*" and not parser.valid_id(bid):
        return ["ERR ARG"]
    if bid != "*" and bid not in vault.books:
        return ["ERR NO_BOOK"]
    if token != "-" and not parser.valid_text(token):
        return ["ERR ARG"]
    hits = collect(vault, bid, token)
    lines = ["RESULT %d" % len(hits)]
    for note in hits:
        lines.append(ranking.format_row(vault, note))
    return lines
