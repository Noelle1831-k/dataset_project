"""Filtering, predicate matching and party listing helpers."""

from parser import CLASSES


def matches_class(ch, cls):
    if cls not in CLASSES:
        return False
    return ch["cls"] == cls


def by_class(roster, cls):
    matches = []
    for ch in roster:
        if matches_class(ch, cls):
            matches.append(ch)
    return sorted(matches, key=lambda ch: (-ch["power"], ch["id"]))


def party_ids(store):
    result = []
    for cid in sorted(store.party):
        if store.get(cid) is not None:
            result.append(cid)
    return result


def query_kind(tokens):
    if len(tokens) == 3 and tokens[1] == "CLASS":
        if tokens[2] in CLASSES:
            return "class", tokens[2]
        return None
    if len(tokens) == 2 and tokens[1] == "PARTY":
        return "party", None
    return None
