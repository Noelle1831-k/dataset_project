"""Filtering and range scans over the entry store."""

import ranking


def matches(entry, folder, min_kb):
    if entry.size < min_kb:
        return False
    if folder == "*":
        return True
    return entry.folder == folder


def scan(store, folder, min_kb):
    picked = []
    for entry in store.live():
        if matches(entry, folder, min_kb):
            picked.append(entry)
    return ranking.sort_entries(picked)


def list_rows(store, folder, min_kb):
    rows = scan(store, folder, min_kb)
    lines = ["OK %d" % len(rows)]
    for entry in rows:
        lines.append("%d %s %d %s" % (entry.eid, entry.name, entry.size, entry.folder))
    return lines


def count_in_folder(store, folder):
    total = 0
    for entry in store.live():
        if entry.folder == folder:
            total += 1
    return total
