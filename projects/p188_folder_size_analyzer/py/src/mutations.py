"""Create, update and delete transitions with invariant checks."""

import history
import parser
import ranking
import store


def do_add(state, args):
    """ADD <id> <parent> <name> <size> <files>."""
    if len(args) != 5:
        return ["ERR SYNTAX"]
    fid = parser.parse_id(args[0])
    parent = parser.parse_parent(args[1])
    size = parser.parse_nonneg(args[3])
    files = parser.parse_nonneg(args[4])
    if fid is None or parent is None or size is None or files is None:
        return ["ERR ARG"]
    if not parser.valid_name(args[2]):
        return ["ERR ARG"]
    if len(state["folders"]) >= store.MAX_FOLDERS:
        return ["ERR LIMIT"]
    if store.find_folder(state, fid) is not None:
        return ["ERR DUP_ID"]
    if parent != 0 and store.find_folder(state, parent) is None:
        return ["ERR PARENT"]
    record = {
        "id": fid,
        "parent": parent,
        "name": args[2],
        "size": size,
        "files": files,
    }
    path = store.folder_path(state, record)
    if store.path_exists(state, path) is not None:
        return ["ERR DUP_PATH"]
    store.insert_folder(state, record)
    history.record(state, {"kind": "ADD", "ids": [fid]})
    return ["OK ADD %d %s" % (fid, path)]


def do_update(state, args):
    """UPD <id> <size> <files> rewrites the folder's own counters."""
    if len(args) != 3:
        return ["ERR SYNTAX"]
    fid = parser.parse_id(args[0])
    size = parser.parse_nonneg(args[1])
    files = parser.parse_nonneg(args[2])
    if fid is None or size is None or files is None:
        return ["ERR ARG"]
    folder = store.find_folder(state, fid)
    if folder is None:
        return ["ERR NOT_FOUND"]
    history.record(
        state,
        {"kind": "UPD", "id": fid, "size": folder["size"], "files": folder["files"]},
    )
    folder["size"] = size
    folder["files"] = files
    totals = ranking.subtree_totals(state)
    return ["OK UPD %d %d" % (fid, totals[fid][0])]


def do_delete(state, args):
    """DEL <id> drops the folder together with its whole subtree."""
    if len(args) != 1:
        return ["ERR SYNTAX"]
    fid = parser.parse_id(args[0])
    if fid is None:
        return ["ERR ARG"]
    folder = store.find_folder(state, fid)
    if folder is None:
        return ["ERR NOT_FOUND"]
    rows = store.descendant_rows(state, fid)
    snapshot = [dict(folder)]
    for row in rows:
        snapshot.append(dict(row))
    for row in reversed(snapshot):
        if store.find_folder(state, row["id"]) is not None:
            store.remove_folder(state, store.find_folder(state, row["id"]))
    history.record(state, {"kind": "DEL", "records": snapshot})
    return ["OK DEL %d %d" % (fid, len(snapshot))]
