"""Subtree rollups and deterministic multi-key ranking."""

import store


def subtree_totals(state):
    """Roll own counters upward; deepest records are folded in first."""
    totals = {}
    for folder in state["folders"]:
        totals[folder["id"]] = [folder["size"], folder["files"]]
    ordered = sorted(state["folders"], key=lambda f: -store.folder_depth(state, f))
    for folder in ordered:
        parent = folder["parent"]
        if parent != 0 and parent in totals:
            totals[parent][0] += totals[folder["id"]][0]
            totals[parent][1] += totals[folder["id"]][1]
    return totals


def ranked(state):
    """Rows of (folder, total size, total files, path) sorted by size desc, path asc."""
    totals = subtree_totals(state)
    rows = []
    for folder in state["folders"]:
        part = totals[folder["id"]]
        rows.append([folder, part[0], part[1], store.folder_path(state, folder)])
    rows.sort(key=lambda row: (-row[1], row[3]))
    return rows


def top_k(state, count):
    """At most count leading rows; count is already validated positive."""
    rows = ranked(state)
    if count < len(rows):
        rows = rows[:count]
    return rows
