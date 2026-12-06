"""Predicate filtering and ordered scans over the event store."""


def collect(store):
    out = []
    for eid in store.order:
        ev = store.events.get(eid)
        if ev is not None:
            out.append(ev)
    return out


def by_severity(events, min_sev):
    out = []
    for ev in events:
        if ev.sev >= min_sev:
            out.append(ev)
    return out


def by_source(events, src):
    out = []
    for ev in events:
        if ev.src == src:
            out.append(ev)
    return out


def source_names(events):
    names = []
    for ev in events:
        if ev.src not in names:
            names.append(ev.src)
    return names
