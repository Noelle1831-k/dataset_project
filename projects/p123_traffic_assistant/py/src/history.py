"""Undo journal storing inverse snapshots of road mutations."""

from store import clone_road, remove_road, store_road

MAX_HISTORY = 2000


def record(state, kind, road_id, before):
    entry = {
        "kind": kind,
        "id": road_id,
        "before": clone_road(before),
    }
    state["history"].append(entry)
    if len(state["history"]) > MAX_HISTORY:
        state["history"].pop(0)


def undo_last(state):
    if not state["history"]:
        return "ERR NO_UNDO"
    entry = state["history"].pop()
    kind = entry["kind"]
    road_id = entry["id"]
    before = entry["before"]
    if kind == "ROAD":
        remove_road(state, road_id)
    elif kind == "DEL":
        if before is not None:
            store_road(state, clone_road(before))
    else:
        if before is not None:
            store_road(state, clone_road(before))
    return "OK UNDO " + kind + " " + road_id
