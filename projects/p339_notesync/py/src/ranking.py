"""Deterministic integer scoring and top-K ranking with stable tie-breaking."""

import parser
import query


def score_of(note):
    """Composite relevance score; every term is a non-negative integer."""
    total = note.rev * 50
    total += len(note.body) * 2
    total += len(note.tag) * 5
    total += len(note.versions) * 7
    return total


def ranked(st, tag, limit):
    """Return (note, score) pairs sorted by score desc then id asc, truncated."""
    candidates = query.filter_notes(st, tag)
    decorated = []
    for note in candidates:
        decorated.append((note, score_of(note)))
    decorated.sort(key=lambda pair: (-pair[1], pair[0].id))
    if limit < len(decorated):
        return decorated[:limit]
    return decorated


def handle_rank(st, argv):
    if len(argv) != 2:
        return ["ERR ARG"]
    tag, raw_k = argv
    if tag != "*" and not parser.valid_ident(tag, 16):
        return ["ERR ARG"]
    limit = parser.parse_uint(raw_k, 1000000)
    if limit is None:
        return ["ERR ARG"]
    picked = ranked(st, tag, limit)
    if len(picked) == 0:
        return ["RANK EMPTY"]
    out = []
    pos = 0
    for note, score in picked:
        pos += 1
        out.append("RANK %d %s %d" % (pos, note.id, score))
    out.append("RANK END %d" % len(picked))
    return out
