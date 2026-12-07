"""Deterministic ranking and greedy budgeted study planning."""

import query

K_LIMIT = 3000


def rank_key(card):
    """Primary: score desc; then minutes asc; then id asc."""
    return (-card.score, card.minutes, card.cid)


def density_key(card):
    """Greedy plan order: density desc, score desc, minutes asc, id asc."""
    return (-card.density(), -card.score, card.minutes, card.cid)


def rank_cards(cards):
    """Stable multi-key ordering over a candidate list."""
    ordered = sorted(cards, key=rank_key)
    return ordered


def top_cards(store, k, category, min_score):
    """Filtered ranked scan truncated to k entries."""
    picked = query.select(store, category, min_score)
    ordered = rank_cards(picked)
    if k > len(ordered):
        k = len(ordered)
    return ordered[:k]


def build_plan(store, budget):
    """Greedy pack: walk the density order and take whatever still fits."""
    candidates = query.select(store, "*", 0)
    ordered = sorted(candidates, key=density_key)
    picks = []
    used = 0
    total = 0
    for card in ordered:
        if card.minutes > budget - used:
            continue
        used += card.minutes
        total += card.score
        picks.append(card)
    return picks, used, total
