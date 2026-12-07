"""Deterministic multi-key idea ranking."""

from query import ideas_on_page, inbound_strength


def weight_score(idea):
    return idea["weight"] * 10


def idea_score(store, idea):
    strength = inbound_strength(store, idea["id"])
    return weight_score(idea) + strength * 3


def rank_page(store, page, limit, kind):
    candidates = []
    for idea in ideas_on_page(store, page):
        if kind != "*" and idea["kind"] != kind:
            continue
        score = idea_score(store, idea)
        candidates.append((idea, score))
    candidates.sort(key=lambda pair: (-pair[1], pair[0]["id"]))
    return candidates[:limit]


def format_rank(rows):
    lines = ["RANK %d" % len(rows)]
    for idea, score in rows:
        lines.append("ITEM %d %d" % (idea["id"], score))
    return lines
