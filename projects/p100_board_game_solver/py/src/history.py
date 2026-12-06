"""Undo stack: action recording and inverse state replay."""

from store import get_player, is_ready, remove_player, set_cell


def history_depth(state):
    return len(state.history)


def last_kind(state):
    if not state.history:
        return ""
    return state.history[-1]["kind"]


def restore_cell(state, entry):
    value = entry["value"]
    set_cell(state, entry["cell"], value)
    if value > 0 and state.consumed > 0:
        state.consumed -= 1


def undo_add(state, entry):
    if remove_player(state, entry["id"]):
        return ["OK UNDO ADD " + entry["id"]]
    return ["ERR NOTFOUND"]


def undo_move(state, entry):
    player = get_player(state, entry["id"])
    if player is None:
        return ["ERR NOTFOUND"]
    player["pos"] = entry["pos"]
    player["res"] = entry["res"]
    player["score"] = entry["score"]
    restore_cell(state, entry)
    return ["OK UNDO MOVE " + entry["id"]]


def undo_act(state, entry):
    player = get_player(state, entry["id"])
    if player is None:
        return ["ERR NOTFOUND"]
    player["score"] = entry["score"]
    player["res"] = player["res"] + 1
    restore_cell(state, entry)
    return ["OK UNDO ACT " + entry["id"]]


def undo_seed(state, entry):
    set_cell(state, entry["cell"], entry["value"])
    return ["OK UNDO SEED %d" % entry["cell"]]


def cmd_undo(state, tokens):
    if len(tokens) != 1:
        return ["ERR SYNTAX"]
    if not is_ready(state):
        return ["ERR NOBOARD"]
    if not state.history:
        return ["ERR NOHIST"]
    entry = state.history.pop()
    kind = entry["kind"]
    state.tick += 1
    if kind == "ADD":
        return undo_add(state, entry)
    if kind == "SEED":
        return undo_seed(state, entry)
    if kind == "MOVE":
        return undo_move(state, entry)
    if kind == "ACT":
        return undo_act(state, entry)
    return ["ERR SYNTAX"]
