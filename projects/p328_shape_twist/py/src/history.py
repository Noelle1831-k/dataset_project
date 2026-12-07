"""Undo stack that records placement mutations and replays their inverses."""

PLACE_OP = "PLACE"


def record_place(engine, piece_id, cells):
    entry = {"op": PLACE_OP, "id": piece_id, "cells": tuple(cells)}
    engine.history.append(entry)
    return entry


def history_depth(engine):
    return len(engine.history)


def undo(engine, steps):
    if steps < 1 or steps > len(engine.history):
        return None
    done = 0
    while done < steps:
        entry = engine.history.pop()
        piece = engine.pieces[entry["id"]]
        for cx, cy in entry["cells"]:
            engine.occupied[cy][cx] = None
        piece["placed"] = False
        done += 1
    return len(engine.history)


def reset(engine):
    engine.history = []
    return 0
