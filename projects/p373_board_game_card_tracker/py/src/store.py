"""Core card containers and shared domain constants."""

CAPACITY = 64
MAX_TAGS = 3
MAX_HISTORY = 128
CONDS = ["POOR", "PLAYED", "GOOD", "EXCELLENT", "NEAR_MINT", "MINT"]
SCORES = {
    "POOR": 10,
    "PLAYED": 25,
    "GOOD": 40,
    "EXCELLENT": 60,
    "NEAR_MINT": 80,
    "MINT": 100,
}


class Card:
    def __init__(self, cid, name, qty, cond, folder, tags):
        self.id = cid
        self.name = name
        self.qty = qty
        self.cond = cond
        self.folder = folder
        self.tags = list(tags)

    def clone(self):
        return Card(self.id, self.name, self.qty, self.cond, self.folder, self.tags)


def new_state():
    return {"cards": {}, "history": []}


def card_value(card):
    return card.qty * SCORES[card.cond]


def get_card(state, cid):
    return state["cards"].get(cid)


def put_card(state, card):
    if card.id not in state["cards"] and len(state["cards"]) >= CAPACITY:
        return False
    state["cards"][card.id] = card
    return True


def delete_card(state, cid):
    if cid not in state["cards"]:
        return False
    del state["cards"][cid]
    return True


def all_cards(state):
    return list(state["cards"].values())


def cards_by_id(state):
    return sorted(all_cards(state), key=lambda card: card.id)


def tags_text(card):
    return ",".join(sorted(card.tags)) if card.tags else "-"
