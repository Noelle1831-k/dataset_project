"""Filtering, range scans, listing and predicate matching over clients."""


def match_risk(client, risk):
    """Predicate: risk band equality, or wildcard when risk is None."""
    if risk is None:
        return True
    return client.risk == risk


def match_active(client):
    """A client participates in queries only while active."""
    return client.active


def select_clients(store, risk):
    """Collect ordered client records passing the risk predicate."""
    picked = []
    for cl in store.clients:
        if not match_active(cl):
            continue
        if not match_risk(cl, risk):
            continue
        picked.append(cl)
    return picked


def range_scan(store, low_cap, high_cap):
    """Return active clients whose capital falls in [low, high]."""
    hits = []
    i = 0
    while i < len(store.clients):
        cl = store.clients[i]
        i += 1
        if not cl.active:
            continue
        if cl.capital < low_cap:
            continue
        if cl.capital > high_cap:
            continue
        hits.append(cl)
    return hits


def find_by_name(store, name):
    """Linear scan for the first active client with the given name."""
    for cl in store.clients:
        if cl.active and cl.name == name:
            return cl
    return None


def client_line(client):
    """Canonical CLIENT output row for list/query responses."""
    active = 1 if client.active else 0
    return "CLIENT %d %s %d %d %d %d %d" % (
        client.cid,
        client.name,
        client.risk,
        active,
        client.capital,
        client.goal,
        client.score,
    )


def alloc_line(client):
    """Canonical ALLOC output row for the four sleeves."""
    return "ALLOC %d %d %d %d" % (
        client.alloc[0],
        client.alloc[1],
        client.alloc[2],
        client.alloc[3],
    )


def distinct_risks(store):
    """Sorted list of risk bands currently represented among active clients."""
    seen = {}
    for cl in store.clients:
        if cl.active:
            seen[cl.risk] = True
    return sorted(seen.keys())
