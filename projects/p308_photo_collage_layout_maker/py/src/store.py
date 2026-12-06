"""Canvas state, photo container, collision tests and first-fit placement."""

MAX_PHOTOS = 64
MAX_W = 80
MAX_H = 40
MAX_BORDER = 8
MAX_EFFECT = 3


def new_state():
    return {"ready": False, "cw": 0, "ch": 0, "items": [], "hist": []}


def reset_state(state, cw, ch):
    state["ready"] = True
    state["cw"] = cw
    state["ch"] = ch
    state["items"] = []
    state["hist"] = []


def item_count(state):
    return len(state["items"])


def find_index(state, pid):
    items = state["items"]
    i = 0
    while i < len(items):
        if items[i]["id"] == pid:
            return i
        i += 1
    return -1


def overlaps(state, x, y, w, h, ignore_id):
    items = state["items"]
    i = 0
    while i < len(items):
        it = items[i]
        if it["id"] != ignore_id:
            if x < it["x"] + it["w"] and it["x"] < x + w:
                if y < it["y"] + it["h"] and it["y"] < y + h:
                    return True
        i += 1
    return False


def fit_position(state, w, h):
    cw = state["cw"]
    ch = state["ch"]
    yy = 0
    while yy < ch:
        if yy + h > ch:
            break
        xx = 0
        while xx < cw:
            if xx + w > cw:
                break
            if not overlaps(state, xx, yy, w, h, None):
                return (xx, yy)
            xx += 1
        yy += 1
    return None


def make_item(pid, x, y, w, h):
    return {"id": pid, "x": x, "y": y, "w": w, "h": h, "border": 0, "effect": 0}


def append_item(state, item):
    state["items"].append(item)
    return len(state["items"]) - 1


def remove_at(state, idx):
    return state["items"].pop(idx)


def clone_items(state):
    snaps = []
    for it in state["items"]:
        snaps.append(dict(it))
    return snaps


def restore_items(state, snaps):
    items = []
    for it in snaps:
        items.append(dict(it))
    state["items"] = items
