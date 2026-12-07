"""Undo stack: records actions and replays their inverse state."""

NODE_KIND = 0
LINK_KIND = 1


def push_node(store, color, r, c):
    entry = {"kind": NODE_KIND, "color": color, "cells": [(r, c)], "prev": [0]}
    store.push_history(entry)


def push_link(store, color, cells, prev):
    entry = {"kind": LINK_KIND, "color": color, "cells": list(cells), "prev": list(prev)}
    store.push_history(entry)


def depth(store):
    return len(store.history)


def undo(store):
    """Pop one recorded action and restore the previous board state."""
    entry = store.pop_history()
    if entry is None:
        return None
    if entry["kind"] == NODE_KIND:
        r, c = entry["cells"][0]
        store.put(r, c, 0)
        store.remove_anchor(entry["color"], r, c)
        return "OK UNDO NODE %d %d %d" % (entry["color"], r, c)
    cells = entry["cells"]
    prev = entry["prev"]
    for i in range(len(cells)):
        r, c = cells[i]
        store.put(r, c, prev[i])
    store.clear_link(entry["color"])
    return "OK UNDO LINK %d %d" % (entry["color"], len(cells))
