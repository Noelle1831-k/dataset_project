"""Filtering, prefix scans and the immediate alert feed."""

ALERT_RISK = 9000


def _row(item):
    return "ROW %d %d %d %s %s" % (
        item.iid, item.sev, item.risk, item.asset, item.state)


def cmd_query(store, state, min_risk):
    rows = []
    for item in store.items:
        if state != "*" and item.state != state:
            continue
        if item.risk < min_risk:
            continue
        rows.append(item)
    lines = ["OK %d" % len(rows)]
    for item in rows:
        lines.append(_row(item))
    return lines


def cmd_scan(store, prefix, min_risk):
    rows = []
    for item in store.items:
        if not item.asset.startswith(prefix):
            continue
        if item.risk < min_risk:
            continue
        rows.append(item)
    rows.sort(key=lambda it: (-it.risk, it.iid))
    lines = ["OK %d" % len(rows)]
    for item in rows:
        lines.append(_row(item))
    return lines


def cmd_alerts(store):
    rows = []
    for item in store.items:
        if item.state == "OPEN" and item.risk >= ALERT_RISK:
            rows.append(item)
    rows.sort(key=lambda it: (-it.risk, it.iid))
    lines = ["OK %d" % len(rows)]
    for item in rows:
        lines.append("ALERT %d %d %s" % (item.iid, item.risk, item.asset))
    return lines
