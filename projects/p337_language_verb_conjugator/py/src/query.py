"""Filtering, prefix scans and conjugation lookups over the verb store."""

from ranking import conjugate


def match_prefix(text, prefix):
    """Manual prefix scan; empty prefix matches everything."""
    if prefix == "":
        return True
    if len(prefix) > len(text):
        return False
    idx = 0
    while idx < len(prefix):
        if text[idx] != prefix[idx]:
            return False
        idx += 1
    return True


def select(store, lang, group, prefix):
    """Filtered listing ordered by infinitive ascending, then id ascending."""
    picked = []
    for verb in store.all_verbs():
        if lang != "*" and verb.lang != lang:
            continue
        if group != "*" and verb.group != group:
            continue
        if not match_prefix(verb.inf, prefix):
            continue
        picked.append(verb)
    picked.sort(key=lambda verb: (verb.inf, verb.vid))
    return picked


def resolve_form(verb, tense, person):
    """Conjugation for a listed verb, or None when the slot does not exist."""
    return conjugate(verb, tense, person)


def slot_used(verb, ti, pi):
    slot = ti * 6 + pi
    if slot < 0 or slot >= len(verb.ovr):
        return False
    return verb.ovr[slot] != ""


def scan_by_lang(store, lang):
    """All verbs of one language in identifier order."""
    out = []
    for verb in store.all_verbs():
        if verb.lang == lang:
            out.append(verb)
    return out
