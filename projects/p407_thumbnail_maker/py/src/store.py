"""Core thumbnail asset containers, indexing and snapshot helpers."""

from parser import valid_id

MAX_ASSETS = 12
MAX_LAYERS = 8

EMPTY_FORMAT = "none"


def new_state():
    return {"assets": []}


def find_index(state, asset_id):
    for index in range(len(state["assets"])):
        if state["assets"][index]["id"] == asset_id:
            return index
    return -1


def get_asset(state, asset_id):
    index = find_index(state, asset_id)
    if index < 0:
        return None
    return state["assets"][index]


def has_capacity(state):
    return len(state["assets"]) < MAX_ASSETS


def build_asset(asset_id, width, height, color):
    return {
        "id": asset_id,
        "width": width,
        "height": height,
        "bg": [color[0], color[1], color[2]],
        "layers": [],
        "filters": 0,
        "last_format": EMPTY_FORMAT,
        "exports": 0,
    }


def build_layer(kind, x, y, w, h, color, label):
    return {
        "kind": kind,
        "x": x,
        "y": y,
        "w": w,
        "h": h,
        "color": [color[0], color[1], color[2]],
        "label": label,
    }


def copy_asset(asset):
    copied = {
        "id": asset["id"],
        "width": asset["width"],
        "height": asset["height"],
        "bg": list(asset["bg"]),
        "layers": [],
        "filters": asset["filters"],
        "last_format": asset["last_format"],
        "exports": asset["exports"],
    }
    for layer in asset["layers"]:
        copied["layers"].append({
            "kind": layer["kind"],
            "x": layer["x"],
            "y": layer["y"],
            "w": layer["w"],
            "h": layer["h"],
            "color": list(layer["color"]),
            "label": layer["label"],
        })
    return copied


def clone_state(state):
    return {"assets": [copy_asset(asset) for asset in state["assets"]]}


def restore_state(state, snapshot):
    state["assets"] = [copy_asset(asset) for asset in snapshot["assets"]]


def remove_asset_at(state, index):
    state["assets"].pop(index)


def ident_is_free(state, asset_id):
    return valid_id(asset_id) and find_index(state, asset_id) < 0
