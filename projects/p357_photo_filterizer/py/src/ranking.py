"""Deterministic multi-key ranking: brightness descending, identifier ascending."""

import analytics


def scored(store, ids):
    entries = []
    for ident in ids:
        image = store.get(ident)
        tone = analytics.mean_luma(image)
        entries.append((tone, ident))
    return entries


def ranked(store, ids):
    entries = scored(store, ids)
    entries.sort(key=lambda entry: (-entry[0], entry[1]))
    return entries


def top(store, ids, limit):
    entries = ranked(store, ids)
    if limit < len(entries):
        return entries[:limit]
    return entries


def rank_line(store, ids, limit):
    picked = top(store, ids, limit)
    parts = ["OK RANK %d" % len(picked)]
    for tone, ident in picked:
        parts.append("%s:%d" % (ident, tone))
    return " ".join(parts)


def list_line(ids):
    parts = ["OK LIST %d" % len(ids)]
    for ident in ids:
        parts.append(ident)
    return " ".join(parts)
