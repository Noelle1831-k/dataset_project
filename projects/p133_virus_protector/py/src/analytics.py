"""Exact integer statistics for the threat registry."""

from parser import STATUS_DETECTED, STATUS_QUARANTINED, STATUS_REMOVED


def active_records(store):
    active = []
    for threat in store.values():
        if threat.status != STATUS_REMOVED:
            active.append(threat)
    return active


def summarize(store):
    total = store.total()
    active = active_records(store)
    detected = 0
    quarantined = 0
    removed = 0
    for threat in store.values():
        if threat.status == STATUS_DETECTED:
            detected += 1
        elif threat.status == STATUS_QUARANTINED:
            quarantined += 1
        elif threat.status == STATUS_REMOVED:
            removed += 1
    byte_total = 0
    severity_total = 0
    maximum = 0
    risk = 0
    for threat in active:
        byte_total += threat.size
        severity_total += threat.severity
        if threat.severity > maximum:
            maximum = threat.severity
        risk += threat.severity * 1000000
    risk += byte_total
    count = len(active)
    mean = severity_total // count if count > 0 else 0
    median = 0
    if count > 0:
        values = sorted(threat.severity for threat in active)
        median = values[(count - 1) // 2]
    fields = [
        "total=" + str(total),
        "active=" + str(count),
        "detected=" + str(detected),
        "quarantined=" + str(quarantined),
        "removed=" + str(removed),
        "bytes=" + str(byte_total),
        "mean=" + str(mean),
        "median=" + str(median),
        "max=" + str(maximum),
        "risk=" + str(risk),
    ]
    return "STATS " + " ".join(fields)
