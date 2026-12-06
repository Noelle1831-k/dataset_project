"""Create/update/delete transitions over the verb store."""

from parser import TENSES, PERSONS, find_index
from store import Verb


def add_verb(store, vid, lang, inf, group, stem):
    """Register a fresh verb; duplicate identifiers are rejected."""
    if store.has(vid):
        return "ERR DUP", None
    verb = Verb(vid, lang, inf, group, stem)
    store.put(verb)
    return None, {"op": "ADD", "id": vid, "prev": None}


def set_field(store, vid, key, value):
    """Mutate one morphology field, keeping a pre-image for rollback."""
    verb = store.get(vid)
    if verb is None:
        return "ERR NOTFOUND", None
    prev = verb.clone()
    if key == "stem":
        verb.stem = value
    elif key == "inf":
        verb.inf = value
    elif key == "group":
        verb.group = value
    else:
        return "ERR KEY", None
    return None, {"op": "SET", "id": vid, "prev": prev}


def set_override(store, vid, tense, person, form):
    """Pin an irregular surface form into an explicit override slot."""
    verb = store.get(vid)
    if verb is None:
        return "ERR NOTFOUND", None
    ti = find_index(tense, TENSES)
    pi = find_index(person, PERSONS)
    slot = ti * 6 + pi
    if slot < 0 or slot >= len(verb.ovr):
        return "ERR ARG", None
    prev = verb.clone()
    verb.ovr[slot] = form
    return None, {"op": "OVR", "id": vid, "prev": prev}


def clear_override(store, vid, tense, person):
    """Drop one override slot; harmless when the slot was already empty."""
    verb = store.get(vid)
    if verb is None:
        return "ERR NOTFOUND", None
    ti = find_index(tense, TENSES)
    pi = find_index(person, PERSONS)
    prev = verb.clone()
    verb.ovr[ti * 6 + pi] = ""
    return None, {"op": "OVR", "id": vid, "prev": prev}


def delete_verb(store, vid):
    """Remove a verb entirely; the full pre-image is captured for undo."""
    verb = store.get(vid)
    if verb is None:
        return "ERR NOTFOUND", None
    prev = verb.clone()
    store.remove(vid)
    return None, {"op": "DEL", "id": vid, "prev": prev}
