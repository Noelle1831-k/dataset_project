"""Undo stack holding inverse snapshots for every accepted mutation."""

import store

MAX_HISTORY = store.MAX_HISTORY


def create_history():
    return {"entries": [], "capacity": MAX_HISTORY}


def record(hist, ident, prior):
    """Push the pre-mutation snapshot; oldest slot is evicted when full."""
    entries = hist["entries"]
    entries.append({"id": ident, "prior": prior})
    if len(entries) > hist["capacity"]:
        del entries[0]


def depth(hist):
    return len(hist["entries"])


def restore(ctx, prior, ident):
    """Reapply a snapshot: absent prior means the record never existed."""
    if prior is None:
        index = store.find_index(ctx["store"], ident)
        if index < 0:
            return False
        store.remove_at(ctx["store"], index)
        return True
    current = store.by_id(ctx["store"], ident)
    if current is not None:
        current["day"] = prior["day"]
        current["symptom"] = prior["symptom"]
        current["severity"] = prior["severity"]
        current["duration"] = prior["duration"]
        return True
    fresh = store.record(
        prior["id"], prior["day"], prior["symptom"],
        prior["severity"], prior["duration"],
    )
    return store.append_record(ctx["store"], fresh)


def undo(ctx):
    """Pop one snapshot and emit the resulting stack depth."""
    hist = ctx["history"]
    entries = hist["entries"]
    if not entries:
        return ["ERR EMPTY_HISTORY"]
    top = entries[-1]
    if not restore(ctx, top["prior"], top["id"]):
        return ["ERR CAPACITY"]
    entries.pop()
    return ["OK " + str(len(entries))]
