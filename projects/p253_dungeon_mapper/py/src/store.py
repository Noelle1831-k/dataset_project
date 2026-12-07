"""Map containers, capacity rules, lookup, and snapshot primitives."""
from parser import CliError

MAX_TILES = 64
MAX_EDGES = 256
MAX_HISTORY = 40
MAX_DIM = 50


def new_state():
    return {
        "ready": False,
        "w": 0,
        "h": 0,
        "tiles": {},
        "edges": [],
        "history": [],
    }


def ensure_ready(state):
    if not state["ready"]:
        raise CliError("NOINIT")


def init_state(state, w, h):
    state["ready"] = True
    state["w"] = w
    state["h"] = h
    state["tiles"] = {}
    state["edges"] = []
    state["history"] = []
    return state


def find_tile(state, tile_id):
    return state["tiles"].get(tile_id)


def position_owner(state, x, y):
    for tile_id, tile in state["tiles"].items():
        if tile["x"] == x and tile["y"] == y:
            return tile_id
    return None


def snapshot_map(state):
    tiles = {}
    for tile_id, tile in state["tiles"].items():
        tiles[tile_id] = {
            "kind": tile["kind"],
            "x": tile["x"],
            "y": tile["y"],
            "value": tile["value"],
        }
    return {
        "ready": state["ready"],
        "w": state["w"],
        "h": state["h"],
        "tiles": tiles,
        "edges": [(edge[0], edge[1]) for edge in state["edges"]],
    }


def restore_map(state, snap):
    state["ready"] = snap["ready"]
    state["w"] = snap["w"]
    state["h"] = snap["h"]
    state["tiles"] = snap["tiles"]
    state["edges"] = snap["edges"]
    return state
