"""Predicate filtering, availability scans, and canonical row formatting."""

from store import SCORES, cards_by_id, card_value, tags_text


def matches(card, folder, tag, minimum, min_qty):
    if folder is not None and card.folder != folder:
        return False
    if tag is not None and tag not in card.tags:
        return False
    if minimum is not None and SCORES[card.cond] < SCORES[minimum]:
        return False
    if card.qty < min_qty:
        return False
    return True


def search_cards(state, folder, tag, minimum, min_qty):
    rows = []
    for card in cards_by_id(state):
        if not matches(card, folder, tag, minimum, min_qty):
            continue
        rows.append(card)
    return rows


def format_card(card):
    return "CARD {} {} {} {} {} {} {}".format(
        card.id, card.name, card.qty, card.cond, card.folder,
        tags_text(card), card_value(card),
    )


def available_cards(state):
    return [card for card in cards_by_id(state) if card.qty >= 2]
