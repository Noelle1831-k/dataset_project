from store import copy_play


class History:
    """LIFO log of inverse states for every mutating command."""

    def __init__(self):
        self.records = []

    def reset(self):
        self.records = []

    def record(self, op, play):
        self.records.append({"op": op, "play": copy_play(play)})

    def depth(self):
        return len(self.records)

    def pop(self):
        if not self.records:
            return None
        return self.records.pop()


def apply_inverse(store, record):
    """Replay one record backwards; returns 1 when state actually changed."""
    op = record["op"]
    play = record["play"]
    if op == "ADD":
        idx = store.index_of(play["id"])
        if idx < 0:
            return 0
        store.remove_at(idx)
        return 1
    if op == "UPD":
        idx = store.index_of(play["id"])
        if idx < 0:
            return 0
        live = store.plays[idx]
        live["points"] = play["points"]
        live["risk"] = play["risk"]
        return 1
    if op == "DEL":
        if store.has(play["id"]):
            return 0
        if store.at_capacity():
            return 0
        store.insert(copy_play(play))
        return 1
    return 0


def undo(store, hist, k):
    """Revert the last k mutations. Returns (reverted_count, ok)."""
    if k < 1 or k > hist.depth():
        return 0, False
    reverted = 0
    remaining = k
    while remaining > 0:
        record = hist.pop()
        if record is None:
            break
        reverted += apply_inverse(store, record)
        remaining -= 1
    return reverted, True


def do_undo(store, hist, fields):
    from parser import err, parse_int
    if len(fields) != 2:
        return err("SYNTAX")
    k = parse_int(fields[1])
    if k is None:
        return err("ARG")
    if k < 1 or k > 100000:
        return err("RANGE")
    reverted, ok = undo(store, hist, k)
    if not ok:
        return err("UNDO")
    return "OK UNDO " + str(reverted)
