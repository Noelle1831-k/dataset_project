"""Deterministic multi-key ranking with explicit tie-breaking."""

import parser


def better(a, b):
    """True when a outranks b: score desc, hp desc, identifier asc."""
    if a.score != b.score:
        return a.score > b.score
    if a.hp != b.hp:
        return a.hp > b.hp
    return a.eid < b.eid


def selection_sort(rows):
    """Selection sort keeps the comparison order fully explicit."""
    n = len(rows)
    i = 0
    while i < n - 1:
        best = i
        j = i + 1
        while j < n:
            if better(rows[j], rows[best]):
                best = j
            j += 1
        if best != i:
            tmp = rows[i]
            rows[i] = rows[best]
            rows[best] = tmp
        i += 1
    return rows


def rank(w, tokens):
    """RANK <k> emits the top-k active combatants by score."""
    if len(tokens) != 2:
        return ["ERR ARGS"]
    k, ok = parser.parse_int_arg(tokens, 1, 1, 100)
    if not ok:
        return ["ERR RANGE"]
    rows = []
    for ent in w.entities:
        if not ent.active:
            continue
        if ent.kind == "player":
            continue
        rows.append(ent)
    rows = selection_sort(rows)
    take = k if k < len(rows) else len(rows)
    lines = ["RANK %d" % take]
    pos = 1
    for ent in rows:
        if pos > take:
            break
        lines.append("TOP %d %s %d %d %d" % (pos, ent.eid, ent.score, ent.hp, ent.y))
        pos += 1
    return lines


def top_one(w):
    """Best-ranked active entity across all kinds, None when empty."""
    best = None
    for ent in w.entities:
        if not ent.active:
            continue
        if best is None or better(ent, best):
            best = ent
    return best
