COSTS = {"HOUSE": (20, 0), "TEMPLE": (35, 10), "MARKET": (30, 0)}


def new_structure(sid, kind, workers):
    return {"id": sid, "kind": kind, "level": 1, "workers": workers, "active": True}


def new_state():
    return {
        "init": False,
        "turn": 0,
        "gold": 0,
        "food": 0,
        "faith": 0,
        "famine": 0,
        "next_id": 1,
        "items": [],
        "history": [],
    }


def reset_state(state, gold, food, faith):
    state["init"] = True
    state["turn"] = 0
    state["gold"] = gold
    state["food"] = food
    state["faith"] = faith
    state["famine"] = 0
    state["next_id"] = 1
    state["items"] = []
    state["history"] = []


def find_item(state, sid):
    for it in state["items"]:
        if it["id"] == sid:
            return it
    return None


def add_item(state, kind, workers):
    sid = state["next_id"]
    state["next_id"] = sid + 1
    item = new_structure(sid, kind, workers)
    state["items"].append(item)
    return item
