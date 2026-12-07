"""Audit filtering and deterministic row formatting."""

from ranking import rank_threats


def select_status(records, status):
    if status == "ALL":
        return list(records)
    selected = []
    for threat in records:
        if threat.status == status:
            selected.append(threat)
    return selected


def audit(store, status, limit):
    selected = select_status(store.values(), status)
    ordered = rank_threats(selected)
    lines = ["AUDIT " + str(len(ordered))]
    shown = 0
    for threat in ordered:
        if shown >= limit:
            break
        shown += 1
        line = " ".join([
            "THREAT",
            str(shown),
            threat.ident,
            threat.name,
            str(threat.severity),
            str(threat.size),
            threat.status,
        ])
        lines.append(line)
    return lines
