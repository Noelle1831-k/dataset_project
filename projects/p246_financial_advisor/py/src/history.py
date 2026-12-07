"""Undo/rollback stack: action recording and inverse state replay."""


def record_undo(store):
    """Pop the newest record and restore the state captured before it."""
    entry = store.pop_history()
    if entry is None:
        return None
    kind = entry.get("kind")
    if kind == "ADDCLIENT":
        cid = entry.get("cid")
        client = store.find(cid)
        if client is not None:
            store.clients = [c for c in store.clients if c.cid != cid]
            store.by_id.pop(cid, None)
        return kind
    if kind == "ADVISE":
        client = store.find(entry.get("cid"))
        if client is not None:
            client.alloc = list(entry.get("before_alloc"))
            client.score = entry.get("before_score")
        return kind
    if kind == "DELCLIENT":
        client = store.find(entry.get("cid"))
        if client is not None:
            client.active = entry.get("before_active", True)
        return kind
    if kind == "STEP":
        store.tick = entry.get("before_tick")
        store.wealth = entry.get("before_wealth")
        caps = entry.get("caps") or []
        i = 0
        while i < len(caps):
            cid = caps[i][0]
            cap = caps[i][1]
            client = store.find(cid)
            if client is not None:
                client.capital = cap
            i += 1
        return kind
    return None


def history_depth(store):
    """Number of replayable actions currently retained."""
    return len(store.history)
