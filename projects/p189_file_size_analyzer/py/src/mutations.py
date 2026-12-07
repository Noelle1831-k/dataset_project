"""State transitions for ADD, UPDATE, DEL and CAP with invariant checks."""

import parser
import history as history_mod


def cmd_add(store, hist, args):
    if len(args) < 3:
        return ["ERR MISSING_ARG"]
    if len(args) > 3:
        return ["ERR BAD_ARG"]
    fid = args[0]
    size = parser.parse_size(args[1])
    path = args[2]
    if not parser.valid_id(fid):
        return ["ERR BAD_ARG"]
    if size is None:
        return ["ERR BAD_ARG"]
    if not parser.valid_path(path):
        return ["ERR BAD_ARG"]
    if store.has(fid):
        return ["ERR DUP_ID"]
    if store.is_full():
        return ["ERR FULL"]
    if not store.insert(fid, size, path):
        return ["ERR FULL"]
    hist.record("ADD", fid, size, path)
    return ["OK ADD %s %d" % (fid, size)]


def cmd_update(store, hist, args):
    if len(args) < 2:
        return ["ERR MISSING_ARG"]
    if len(args) > 2:
        return ["ERR BAD_ARG"]
    fid = args[0]
    size = parser.parse_size(args[1])
    if not parser.valid_id(fid) or size is None:
        return ["ERR BAD_ARG"]
    previous = store.update_size(fid, size)
    if previous is None:
        return ["ERR NO_ID"]
    hist.record("UPDATE", fid, previous, store.get(fid)["path"])
    return ["OK UPDATE %s %d" % (fid, size)]


def cmd_del(store, hist, args):
    if len(args) < 1:
        return ["ERR MISSING_ARG"]
    if len(args) > 1:
        return ["ERR BAD_ARG"]
    fid = args[0]
    if not parser.valid_id(fid):
        return ["ERR BAD_ARG"]
    record = store.remove(fid)
    if record is None:
        return ["ERR NO_ID"]
    hist.record("DEL", fid, record["size"], record["path"])
    return ["OK DEL %s %d" % (fid, record["size"])]


def cmd_cap(store, hist, args):
    if len(args) < 1:
        return ["ERR MISSING_ARG"]
    if len(args) > 1:
        return ["ERR BAD_ARG"]
    capacity = parser.parse_count(args[0])
    if capacity is None:
        return ["ERR BAD_ARG"]
    store.set_capacity(capacity)
    return ["OK CAP %d" % capacity]


def cmd_undo(store, hist, args):
    steps = 1
    if len(args) > 1:
        return ["ERR BAD_ARG"]
    if len(args) == 1:
        value = parser.parse_int(args[0])
        if value is None or value < 1:
            return ["ERR BAD_ARG"]
        steps = value
    if not hist.can_undo(steps) or steps == 0:
        return ["ERR EMPTY_HISTORY"]
    lines = hist.undo(store, steps)
    if lines is None:
        return ["ERR EMPTY_HISTORY"]
    return ["OK UNDO %d" % steps] + lines
