"""Entity containers, lookups and deterministic layout cost tables."""

MAX_DOCS = 64
MAX_BLOCKS = 256

STYLE_CAPACITY = {"COMPACT": 150, "NORMAL": 120, "WIDE": 96}
TYPE_BONUS = {"LETTER": 5, "MEMO": 10, "REPORT": 15, "SLIDES": 20}


def new_state():
    return {"docs": {}, "order": []}


def find_doc(state, doc_id):
    return state["docs"].get(doc_id)


def find_block(doc, sec_id):
    if doc is None:
        return None
    for block in doc["blocks"]:
        if block["id"] == sec_id:
            return block
    return None


def block_cost(kind, units):
    """Weighted page consumption of one block, in integer layout units."""
    if kind == "TEXT":
        return units * 2
    if kind == "TABLE":
        return units * 4 + 6
    return units * 5


def doc_cost(doc):
    total = 0
    for block in doc["blocks"]:
        total += block_cost(block["kind"], block["units"])
    return total


def doc_score(doc):
    total = doc_cost(doc)
    bonus = TYPE_BONUS.get(doc["type"], 0)
    return total * 10 + len(doc["blocks"]) * 7 + bonus + len(doc["title"]) * 2


def page_capacity(doc):
    return STYLE_CAPACITY.get(doc["style"], STYLE_CAPACITY["NORMAL"])


def copy_state(state):
    """Deep snapshot used by the undo stack."""
    docs = {}
    for doc_id in state["order"]:
        src = state["docs"][doc_id]
        blocks = []
        for block in src["blocks"]:
            blocks.append({"id": block["id"], "kind": block["kind"],
                           "units": block["units"], "heading": block["heading"]})
        docs[doc_id] = {"id": src["id"], "type": src["type"], "title": src["title"],
                        "style": src["style"], "blocks": blocks}
    return {"docs": docs, "order": list(state["order"])}


def restore_state(state, snapshot):
    """Replace live contents with a previously captured snapshot."""
    state["docs"] = snapshot["docs"]
    state["order"] = snapshot["order"]


def append_doc(state, doc):
    state["docs"][doc["id"]] = doc
    state["order"].append(doc["id"])


def remove_doc(state, doc_id):
    if doc_id in state["docs"]:
        del state["docs"][doc_id]
    if doc_id in state["order"]:
        state["order"].remove(doc_id)
