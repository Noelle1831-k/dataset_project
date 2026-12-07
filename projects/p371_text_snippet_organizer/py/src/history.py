"""Bounded undo stack: records inverse snapshots and replays them."""

import store

MAX_HISTORY = 64


def record(hist, op, sid, before):
    entry = {"op": op, "id": sid, "before": None}
    if before is not None:
        entry["before"] = {
            "id": before["id"],
            "tag": before["tag"],
            "lang": before["lang"],
            "chars": before["chars"],
            "score": before["score"],
            "desc": before["desc"],
        }
    if len(hist) >= MAX_HISTORY:
        for i in range(1, len(hist)):
            hist[i - 1] = hist[i]
        hist.pop()
    hist.append(entry)


def depth(hist):
    return len(hist)


def op_undo(st, hist):
    if len(hist) == 0:
        return ["ERR NOHIST"]
    entry = hist.pop()
    op = entry["op"]
    if op == "ADD":
        store.drop_item(st, entry["id"])
        return ["OK UNDO ADD " + str(store.snippet_count(st))]
    item = entry["before"]
    if item is None:
        return ["ERR NOHIST"]
    store.put_item(st, item)
    if op == "DEL":
        return ["OK UNDO DEL " + item["id"] + " " + str(store.snippet_count(st))]
    return ["OK UNDO " + op + " " + item["id"]]
