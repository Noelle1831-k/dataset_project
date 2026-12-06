"""Bounded snapshot stack providing deterministic multi-step undo."""

import store

MAX_HISTORY = 200


def push(state):
    snap = {"cw": state["cw"], "ch": state["ch"], "items": store.clone_items(state)}
    state["hist"].append(snap)
    if len(state["hist"]) > MAX_HISTORY:
        state["hist"].pop(0)
    return len(state["hist"])


def depth(state):
    return len(state["hist"])


def undo(state, steps):
    if steps < 1 or steps > len(state["hist"]):
        return False
    keep = len(state["hist"]) - steps
    snap = state["hist"][keep]
    del state["hist"][keep:]
    state["cw"] = snap["cw"]
    state["ch"] = snap["ch"]
    store.restore_items(state, snap["items"])
    return True


def handle(state, toks):
    import parser as P

    if not P.argc_is(toks, (1, 2)):
        return ["ERR E_SYNTAX"]
    if not state["ready"]:
        return ["ERR E_STATE"]
    steps = 1
    if len(toks) == 2:
        value = P.to_int(toks[1])
        if value is None:
            return ["ERR E_ARG"]
        if not P.in_range(value, 1, MAX_HISTORY):
            return ["ERR E_ARG"]
        steps = value
    if not undo(state, steps):
        return ["ERR E_UNDO"]
    return ["OK UNDO %d %d" % (steps, len(state["hist"]))]
