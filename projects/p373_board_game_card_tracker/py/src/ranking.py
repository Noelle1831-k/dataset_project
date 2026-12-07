"""Deterministic multi-key ranking with explicit tie-breakers."""

from store import SCORES, card_value, all_cards


def sort_key(card, key):
    value = card_value(card)
    score = SCORES[card.cond]
    if key == "VALUE":
        return (-value, -card.qty, -score, card.id)
    if key == "QTY":
        return (-card.qty, -value, card.id)
    if key == "COND":
        return (-score, -value, card.id)
    return (card.name, card.id)


def metric_for(card, key):
    if key == "VALUE":
        return card_value(card)
    if key == "QTY":
        return card.qty
    if key == "COND":
        return SCORES[card.cond]
    return card.name


def rank_cards(state, count, key):
    ranked = sorted(all_cards(state), key=lambda card: sort_key(card, key))
    return ranked[:count]
