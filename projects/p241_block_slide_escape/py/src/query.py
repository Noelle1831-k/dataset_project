"""Read-only state summaries and cell/block inspection."""

import store


def summary(state):
    player = state["player"]
    exit_cell = state["exit"]
    return ("STATE level=%d rows=%d cols=%d player=%d,%d exit=%d,%d "
            "status=%s blocks=%d moves=%d slides=%d ticks=%d history=%d" % (
                state["level"], state["rows"], state["cols"], player[0], player[1],
                exit_cell[0], exit_cell[1], state["status"], len(state["blocks"]),
                state["moves"], state["slides"], state["ticks"], len(state["history"])))


def block_info(state, bid):
    block = state["blocks"].get(bid)
    if block is None:
        return None
    return "STATE BLOCK id=%s r=%d c=%d w=%d h=%d" % (
        bid, block["r"], block["c"], block["w"], block["h"])


def cell_info(state, r, c):
    if not store.in_bounds(state, r, c):
        tile = "OUT"
    elif state["player"] == (r, c):
        tile = "PLAYER"
    elif store.block_at(state, r, c) is not None:
        tile = "BLOCK"
    elif state["exit"] == (r, c):
        tile = "EXIT"
    else:
        tile = "EMPTY"
    return "STATE CELL r=%d c=%d tile=%s" % (r, c, tile)
