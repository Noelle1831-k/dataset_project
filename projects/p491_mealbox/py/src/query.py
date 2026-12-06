"""Read-only predicates: status filtering, listing and occurrence scans."""

import store

STATUS_TOKENS = {
    "OPEN": store.STATUS_OPEN,
    "CONFIRMED": store.STATUS_CONFIRMED,
    "CANCELLED": store.STATUS_CANCELLED,
    "ALL": -1,
}


def resolve_status(tok):
    """Map a LIST argument onto a status code, -1 meaning every status."""
    if tok in STATUS_TOKENS:
        return STATUS_TOKENS[tok]
    return None


def status_counts(state):
    counts = [0, 0, 0]
    for box in state["boxes"]:
        code = box["status"]
        if code >= 0 and code < 3:
            counts[code] += 1
        else:
            counts[0] += 1
    return counts


def select_boxes(state, status):
    """Collect matching boxes ordered by ascending id for stable output."""
    picked = []
    for box in state["boxes"]:
        if status == -1 or box["status"] == status:
            picked.append(box)
    ordered = sorted(picked, key=lambda item: item["id"])
    return ordered


def list_rows(state, status):
    rows = []
    for box in select_boxes(state, status):
        rows.append("%d %s %d %s %d %d" % (
            box["id"],
            box["user"],
            box["day"],
            store.STATUS_NAMES[box["status"]],
            len(box["picks"]),
            box["total"],
        ))
    return rows


def box_pick_total(state, status):
    """Count dish picks held by boxes in the requested status bucket."""
    total = 0
    for box in state["boxes"]:
        if status == -1 or box["status"] == status:
            total += len(box["picks"])
    return total
