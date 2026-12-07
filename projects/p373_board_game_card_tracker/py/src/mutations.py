"""Create, update, tag, and remove transitions with history capture."""

from parser import fail
from store import (
    CAPACITY, MAX_TAGS, Card, card_value, delete_card, get_card, put_card,
)
from history import push_history


def add_card(state, cid, name, qty, cond, folder, tags):
    if cid in state["cards"]:
        fail("DUPLICATE")
    if len(state["cards"]) >= CAPACITY:
        fail("CAPACITY")
    card = Card(cid, name, qty, cond, folder, list(tags))
    put_card(state, card)
    push_history(state, "ADD", card, False)
    return card_value(card)


def update_card(state, cid, field, value):
    card = get_card(state, cid)
    if card is None:
        fail("NOTFOUND")
    old = card.clone()
    if field == "TAG":
        sign, tag = value
        if sign == "+":
            if tag in card.tags:
                fail("DUPLICATE")
            if len(card.tags) >= MAX_TAGS:
                fail("LIMIT")
            card.tags.append(tag)
            card.tags.sort()
        else:
            if tag not in card.tags:
                fail("NOTFOUND")
            card.tags = [item for item in card.tags if item != tag]
    elif field == "QTY":
        card.qty = value
    elif field == "COND":
        card.cond = value
    elif field == "FOLDER":
        card.folder = value
    elif field == "NAME":
        card.name = value
    else:
        fail("DOMAIN")
    push_history(state, "UPDATE", old, True)
    return card


def remove_card(state, cid):
    card = get_card(state, cid)
    if card is None:
        fail("NOTFOUND")
    delete_card(state, cid)
    push_history(state, "REMOVE", card, True)
    return card
