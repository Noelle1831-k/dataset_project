"""Game state containers, fixed level definitions and geometric helpers."""

LEVELS = {
    1: {
        "rows": 5, "cols": 5, "exit": (4, 4),
        "blocks": {
            "B1": (0, 1, 3, 1),
            "B2": (4, 3, 1, 1),
        },
    },
    2: {
        "rows": 6, "cols": 6, "exit": (5, 5),
        "blocks": {
            "B1": (0, 1, 4, 1),
            "B2": (2, 4, 1, 2),
            "B3": (4, 1, 3, 1),
        },
    },
    3: {
        "rows": 7, "cols": 7, "exit": (6, 6),
        "blocks": {
            "B1": (0, 1, 5, 1),
            "B2": (1, 5, 1, 4),
            "B3": (4, 1, 1, 3),
            "B4": (5, 2, 1, 2),
        },
    },
}


def make_state():
    return {
        "level": 0, "rows": 0, "cols": 0,
        "player": (0, 0), "exit": (0, 0),
        "blocks": {}, "status": "IDLE",
        "moves": 0, "slides": 0, "ticks": 0,
        "run_id": 0, "next_run": 1,
        "history": [], "records": [],
        "stats": {"runs": 0, "escaped": 0, "moves": 0,
                  "slides": 0, "undos": 0, "failed": 0},
    }


def reset_state(state, level):
    spec = LEVELS[level]
    state["level"] = level
    state["rows"] = spec["rows"]
    state["cols"] = spec["cols"]
    state["player"] = (0, 0)
    state["exit"] = spec["exit"]
    state["status"] = "ACTIVE"
    state["moves"] = 0
    state["slides"] = 0
    state["ticks"] = 0
    state["run_id"] = state["next_run"]
    state["next_run"] += 1
    state["history"] = []
    state["blocks"] = {}
    for bid, rect in spec["blocks"].items():
        r, c, w, h = rect
        state["blocks"][bid] = {"r": r, "c": c, "w": w, "h": h}
    state["stats"]["runs"] += 1


def in_bounds(state, r, c):
    return 0 <= r < state["rows"] and 0 <= c < state["cols"]


def block_at(state, r, c):
    for bid, block in state["blocks"].items():
        if block["r"] <= r < block["r"] + block["h"]:
            if block["c"] <= c < block["c"] + block["w"]:
                return bid
    return None


def rect_free(state, r, c, w, h, ignore_id=None, avoid_player=False):
    if r < 0 or c < 0 or r + h > state["rows"] or c + w > state["cols"]:
        return False
    for rr in range(r, r + h):
        for cc in range(c, c + w):
            if avoid_player and state["player"] == (rr, cc):
                return False
            if state["exit"] == (rr, cc):
                return False
            found = block_at(state, rr, cc)
            if found is not None and found != ignore_id:
                return False
    return True


def snapshot_core(state):
    blocks = {}
    for bid, block in state["blocks"].items():
        blocks[bid] = dict(block)
    return {
        "level": state["level"], "rows": state["rows"], "cols": state["cols"],
        "player": state["player"], "exit": state["exit"], "blocks": blocks,
        "status": state["status"], "moves": state["moves"],
        "slides": state["slides"], "ticks": state["ticks"],
        "run_id": state["run_id"],
    }


def restore_core(state, snap):
    state["level"] = snap["level"]
    state["rows"] = snap["rows"]
    state["cols"] = snap["cols"]
    state["player"] = snap["player"]
    state["exit"] = snap["exit"]
    state["blocks"] = snap["blocks"]
    state["status"] = snap["status"]
    state["moves"] = snap["moves"]
    state["slides"] = snap["slides"]
    state["ticks"] = snap["ticks"]
    state["run_id"] = snap["run_id"]
