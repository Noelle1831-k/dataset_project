"""Undo stack: inverse records for DEV / FILE / COMMIT transitions."""

import store as st_mod

KIND_DEV = "DEV"
KIND_FILE = "FILE"
KIND_COMMIT = "COMMIT"


def record(store, kind, key, dev, prev_lines, prev_version, changed):
    rec = {
        "kind": kind,
        "key": key,
        "dev": dev,
        "prev_lines": prev_lines,
        "prev_version": prev_version,
        "changed": changed,
    }
    store.history.append(rec)
    while len(store.history) > st_mod.MAX_HISTORY:
        store.history.pop(0)


def undo(store, tokens):
    if len(tokens) != 1:
        return "ERR SYNTAX"
    if not store.history:
        return "ERR EMPTY"
    rec = store.history.pop()
    kind = rec["kind"]
    if kind == KIND_DEV:
        store.devs.pop(rec["key"], None)
        return "UNDO DEV " + rec["key"]
    if kind == KIND_FILE:
        store.files.pop(rec["key"], None)
        return "UNDO FILE " + rec["key"]
    item = store.files.get(rec["key"])
    if item is None:
        return "ERR EMPTY"
    item.lines = rec["prev_lines"]
    item.version = rec["prev_version"]
    item.lock = rec["dev"]
    item.patches = []
    dev = store.devs.get(rec["dev"])
    if dev is not None:
        dev.commits -= 1
        if dev.commits < 0:
            dev.commits = 0
        dev.lines_changed -= rec["changed"]
        if dev.lines_changed < 0:
            dev.lines_changed = 0
    store.total_commits -= 1
    if store.total_commits < 0:
        store.total_commits = 0
    return "UNDO COMMIT " + item.fid
