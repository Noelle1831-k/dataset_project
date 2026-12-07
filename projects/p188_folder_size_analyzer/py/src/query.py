"""Filtering, range scans and per-folder stat reports."""

import ranking
import store


def range_scan(state, low, high):
    """Folders whose own size lies inside the inclusive [low, high] band."""
    rows = []
    for folder in state["folders"]:
        if low <= folder["size"] <= high:
            rows.append((folder, store.folder_path(state, folder)))
    rows.sort(key=lambda pair: (-pair[0]["size"], pair[1]))
    return rows


def stat_report(state, fid):
    """Assemble the full stat tuple for one folder, or None when missing."""
    folder = store.find_folder(state, fid)
    if folder is None:
        return None
    totals = ranking.subtree_totals(state)
    below = store.descendant_rows(state, fid)
    return {
        "id": fid,
        "path": store.folder_path(state, folder),
        "own": folder["size"],
        "files": folder["files"],
        "total": totals[fid][0],
        "total_files": totals[fid][1],
        "depth": store.folder_depth(state, folder),
        "children": store.child_count(state, fid),
        "descendants": len(below),
    }
