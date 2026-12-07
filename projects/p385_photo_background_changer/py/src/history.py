import store

HISTORY_LIMIT = 64


def clone_canvas(canvas):
    clone = {}
    for key in canvas:
        if key == "mask":
            clone[key] = canvas[key][:]
        else:
            clone[key] = canvas[key]
    return clone


def record(state, cid):
    canvas = state["canvases"].get(cid)
    snapshot = None
    if canvas is not None:
        snapshot = clone_canvas(canvas)
    state["history"].append({"id": cid, "snap": snapshot})
    if len(state["history"]) > HISTORY_LIMIT:
        state["history"].pop(0)


def undo(state):
    if len(state["history"]) == 0:
        return None, "EMPTY_HISTORY"
    entry = state["history"].pop()
    cid = entry["id"]
    snapshot = entry["snap"]
    if snapshot is None:
        store.drop_canvas(state, cid)
        return cid, None
    state["canvases"][cid] = snapshot
    if cid not in state["ids"]:
        state["ids"].append(cid)
    store.restore_ids(state)
    return cid, None
