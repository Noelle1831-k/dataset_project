"""State-changing commands: block CRUD, sliding and player movement."""

import history
import ranking
import store


def _status_guard(state):
    if state["status"] != "ACTIVE":
        return "ERR STATE"
    return None


def add_block(state, bid, r, c, w, h):
    error = _status_guard(state)
    if error is not None:
        return error
    if bid in state["blocks"]:
        return "ERR DUP_BLOCK"
    if w < 1 or h < 1 or r < 0 or c < 0:
        return "ERR ARG"
    if r + h > state["rows"] or c + w > state["cols"]:
        return "ERR BLOCK_BOUNDS"
    if not store.rect_free(state, r, c, w, h, avoid_player=True):
        return "ERR BLOCK_OVERLAP"
    history.push_snapshot(state)
    state["blocks"][bid] = {"r": r, "c": c, "w": w, "h": h}
    return None


def delete_block(state, bid):
    error = _status_guard(state)
    if error is not None:
        return error
    if bid not in state["blocks"]:
        return "ERR NO_BLOCK"
    history.push_snapshot(state)
    del state["blocks"][bid]
    return None


def _slide_reason(state, bid, r, c, w, h):
    if r < 0 or c < 0 or r + h > state["rows"] or c + w > state["cols"]:
        return "ERR BLOCK_BOUNDS"
    for rr in range(r, r + h):
        for cc in range(c, c + w):
            if state["exit"] == (rr, cc):
                return "ERR BLOCK_EXIT"
            if state["player"] == (rr, cc):
                return "ERR BLOCK_PLAYER"
            other = store.block_at(state, rr, cc)
            if other is not None and other != bid:
                return "ERR BLOCK_COLLISION"
    return None


def slide_block(state, bid, dr, dc, steps):
    error = _status_guard(state)
    if error is not None:
        return error
    block = state["blocks"].get(bid)
    if block is None:
        return "ERR NO_BLOCK"
    r = block["r"]
    c = block["c"]
    for _ in range(steps):
        nr = r + dr
        nc = c + dc
        reason = _slide_reason(state, bid, nr, nc, block["w"], block["h"])
        if reason is not None:
            return reason
        r = nr
        c = nc
    history.push_snapshot(state)
    block["r"] = r
    block["c"] = c
    state["slides"] += 1
    state["ticks"] += steps
    state["stats"]["slides"] += 1
    return None


def move_player(state, dr, dc):
    error = _status_guard(state)
    if error is not None:
        return error
    pr, pc = state["player"]
    nr = pr + dr
    nc = pc + dc
    if not store.in_bounds(state, nr, nc):
        return "ERR BOUNDS"
    if store.block_at(state, nr, nc) is not None:
        return "ERR BLOCKED"
    history.push_snapshot(state)
    state["player"] = (nr, nc)
    state["moves"] += 1
    state["ticks"] += 1
    state["stats"]["moves"] += 1
    if state["player"] == state["exit"]:
        state["status"] = "ESCAPED"
        if ranking.record_escape(state):
            state["stats"]["escaped"] += 1
    return None
