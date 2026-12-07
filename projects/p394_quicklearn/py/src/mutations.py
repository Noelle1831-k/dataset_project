"""State transitions for card creation, update and deletion."""

from store import Card


def add_card(store, cid, category, difficulty, minutes, score, title):
    """Create a card, refusing duplicates and capacity overflow."""
    if store.find(cid) is not None:
        return "ERR DUP"
    if store.count() >= 3000:
        return "ERR CAP"
    card = Card(cid, category, difficulty, minutes, score, title)
    if not store.insert(card):
        return "ERR CAP"
    return "OK " + cid + " " + str(store.count())


def update_card(store, cid, difficulty, minutes, score, title):
    """Update metrics (and optionally the title) of an existing card."""
    card = store.find(cid)
    if card is None:
        return "ERR MISSING"
    card.difficulty = difficulty
    card.minutes = minutes
    card.score = score
    if title is not None and len(title) > 0:
        card.title = title
    return "OK " + cid + " " + str(store.count())


def delete_card(store, cid):
    """Delete a card by id, reporting the remaining count."""
    removed = store.remove(cid)
    if removed is None:
        return "ERR MISSING"
    return "OK " + cid + " " + str(store.count())


def validate_title(title):
    """Titles must be non-empty and reasonably short."""
    if title is None:
        return False
    if len(title) == 0 or len(title) > 120:
        return False
    return True
