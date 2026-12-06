"""Tier scans, id lookups and alert filtering over the vendor store."""

from mutations import is_alert


def find_vendor(store, vid):
    if not store.has(vid):
        return None
    return store.get(vid)


def list_by_tier(store, tier):
    rows = []
    for vid in store.all_ids():
        vendor = store.get(vid)
        if vendor["tier"] == tier:
            rows.append(vendor)
    return rows


def alert_vendors(store):
    rows = []
    for vid in store.all_ids():
        vendor = store.get(vid)
        if is_alert(vendor):
            rows.append(vendor)
    return rows


def alert_count(store):
    total = 0
    for vid in store.all_ids():
        if is_alert(store.get(vid)):
            total += 1
    return total
