"""Undo stack: full snapshots recorded before every mutating command."""

import store as store_mod


def push(state, kind, ref):
    snapshot = {
        "kind": kind,
        "ref": ref,
        "sides": state["sides"],
        "dice": state["dice"],
        "levels": state["levels"],
        "rng": state["rng"],
        "next_id": state["next_id"],
        "count": len(state["rolls"]),
    }
    state["history"].append(snapshot)
    if len(state["history"]) > store_mod.MAX_HISTORY:
        del state["history"][0]


def undo(state):
    if not state["history"]:
        return None
    snapshot = state["history"].pop()
    state["sides"] = snapshot["sides"]
    state["dice"] = snapshot["dice"]
    state["levels"] = snapshot["levels"]
    state["rng"] = snapshot["rng"]
    state["next_id"] = snapshot["next_id"]
    if snapshot["count"] < len(state["rolls"]):
        del state["rolls"][snapshot["count"]:]
    return snapshot


def depth(state):
    return len(state["history"])
