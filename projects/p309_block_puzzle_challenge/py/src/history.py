"""Undo snapshots: record pre-mutation state and replay it on demand."""

from store import MAX_HISTORY, make_grid


def take_snapshot(state):
    cells = []
    for r in range(state.size):
        for c in range(state.size):
            cells.append(state.grid[r][c])
    entry = {
        "size": state.size,
        "cells": cells,
        "score": state.score,
        "steps": state.steps,
        "seq_pos": state.seq_pos,
        "active": state.active,
        "lb_len": len(state.leaderboard),
    }
    state.history.append(entry)
    while len(state.history) > MAX_HISTORY:
        del state.history[0]
    return entry


def restore(state, entry):
    size = entry["size"]
    grid = make_grid(size)
    cells = entry["cells"]
    index = 0
    for r in range(size):
        for c in range(size):
            grid[r][c] = cells[index]
            index += 1
    state.grid = grid
    state.score = entry["score"]
    state.steps = entry["steps"]
    state.seq_pos = entry["seq_pos"]
    state.active = entry["active"]
    while len(state.leaderboard) > entry["lb_len"]:
        state.leaderboard.pop()


def cmd_undo(state, args):
    if len(args) != 0:
        return ["ERR ARGS"]
    if len(state.history) == 0:
        return ["ERR NO_HISTORY"]
    entry = state.history.pop()
    restore(state, entry)
    return ["UNDO score=%d steps=%d" % (state.score, state.steps)]
