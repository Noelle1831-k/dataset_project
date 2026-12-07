"""Undo stack: record forward mutations and replay inverse transitions."""

import store

KIND_IMAGE = "IMAGE"
KIND_FILTER = "FILTER"
KIND_APPLY = "APPLY"


def record_image(state, image_id):
    state["history"].append({"kind": KIND_IMAGE, "id": image_id})


def record_filter(state, filter_id):
    state["history"].append({"kind": KIND_FILTER, "id": filter_id})


def record_apply(state, image_id, old_grid):
    state["history"].append({
        "kind": KIND_APPLY,
        "id": image_id,
        "grid": old_grid,
    })


def history_depth(state):
    return len(state["history"])


def undo_last(state):
    if len(state["history"]) == 0:
        return None
    entry = state["history"].pop()
    kind = entry["kind"]
    if kind == KIND_IMAGE:
        store.remove_image(state, entry["id"])
    elif kind == KIND_FILTER:
        store.remove_filter(state, entry["id"])
    else:
        image = store.find_image(state, entry["id"])
        if image is not None:
            image["grid"] = entry["grid"]
    state["undos"] += 1
    return entry
