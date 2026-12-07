"""Filtering and range selection over the buffer registry."""

import parser


def select_lang(e, lang):
    """Buffers with the requested language, ordered by ascending id."""
    items = []
    for bid in sorted(e.buffers.keys()):
        b = e.buffers[bid]
        if lang == "*" or b.lang == lang:
            items.append(b)
    return items


def valid_filter(lang):
    if lang == "*":
        return True
    return parser.valid_lang(lang)


def styles_in_use(e):
    """Style ids referenced by at least one buffer."""
    ids = set()
    for b in e.buffers.values():
        ids.add(b.sid)
    return sorted(ids)


def line_matches(b, needle):
    """Count lines containing the literal needle (case sensitive)."""
    hits = 0
    i = 0
    while i < len(b.lines):
        if needle in b.lines[i]:
            hits += 1
        i += 1
    return hits


def revision_span(e):
    """Total number of applied mutations across all buffers."""
    total = 0
    for b in e.buffers.values():
        total += b.rev
    return total
