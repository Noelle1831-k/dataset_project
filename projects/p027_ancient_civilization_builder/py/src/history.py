HISTORY_LIMIT = 30


def clone_items(items):
    copy = []
    for it in items:
        copy.append({
            "id": it["id"],
            "kind": it["kind"],
            "level": it["level"],
            "workers": it["workers"],
            "active": it["active"],
        })
    return copy


def snapshot(state):
    return {
        "turn": state["turn"],
        "gold": state["gold"],
        "food": state["food"],
        "faith": state["faith"],
        "famine": state["famine"],
        "next_id": state["next_id"],
        "items": clone_items(state["items"]),
    }


def restore(state, snap):
    state["turn"] = snap["turn"]
    state["gold"] = snap["gold"]
    state["food"] = snap["food"]
    state["faith"] = snap["faith"]
    state["famine"] = snap["famine"]
    state["next_id"] = snap["next_id"]
    state["items"] = clone_items(snap["items"])


def push(state):
    stack = state["history"]
    if len(stack) >= HISTORY_LIMIT:
        stack.pop(0)
    stack.append(snapshot(state))


def discard_last(state):
    if state["history"]:
        state["history"].pop()


def undo(state):
    stack = state["history"]
    if not stack:
        return "ERR EMPTY_HISTORY"
    snap = stack.pop()
    restore(state, snap)
    return "OK UNDO"


def history_depth(state):
    depth = 0
    for _ in state["history"]:
        depth += 1
    return depth
