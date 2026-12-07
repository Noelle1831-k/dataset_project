"""Undo journal: records the inverse of every mutating command."""

import store

MAX_HISTORY = 512


def new_history():
    return []


def push(hist, kind, pid, snapshot):
    if len(hist) >= MAX_HISTORY:
        del hist[0]
    hist.append({"kind": kind, "id": pid, "snapshot": snapshot})


def depth(hist):
    return len(hist)


def last_kind(hist):
    if not hist:
        return None
    return hist[-1]["kind"]


def replay(registry, record):
    kind = record["kind"]
    pid = record["id"]
    if kind == "ADD":
        store.remove_port(registry, pid)
    elif kind == "DEL":
        store.insert_port(registry, dict(record["snapshot"]))
    else:
        store.replace_port(registry, pid, record["snapshot"])


def undo(registry, hist):
    if not hist:
        return ["ERR EMPTY"]
    record = hist.pop()
    replay(registry, record)
    return [f"OK UNDO {record['kind']}"]
