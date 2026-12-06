"""Undo stack, action recording and inverse state replay."""

from parser import tokenize  # noqa: F401  (kept for protocol symmetry)
from store import MAX_HIST, copy_log, read_field, write_field

KIND_CREATE = 1
KIND_DELETE = 2
KIND_UPDATE = 3
OP_NAMES = {1: "CREATE", 2: "DELETE", 3: "UPDATE"}


def record(user, action):
    user.hist.append(action)
    if len(user.hist) > MAX_HIST:
        del user.hist[0]


def revert(user, action):
    if action.kind == KIND_CREATE:
        index = user.index_of(action.lid)
        if index >= 0:
            del user.logs[index]
        return True
    if action.kind == KIND_DELETE:
        if action.snap is None:
            return False
        user.logs.append(copy_log(action.snap))
        return True
    log = user.find_log(action.lid)
    if log is None or action.snap is None:
        return False
    if action.field == 6:
        log.date = action.snap.date
    else:
        write_field(log, action.field, read_field(action.snap, action.field))
    return True


def handle_undo(world, toks):
    if len(toks) != 2:
        print("ERR SYNTAX")
        return None
    user = world.find_user(toks[1])
    if user is None:
        print("ERR NOENT")
        return None
    if not user.hist:
        print("ERR EMPTY")
        return None
    action = user.hist.pop()
    if not revert(user, action):
        print("ERR EMPTY")
        return None
    print("OK UNDO " + OP_NAMES[action.kind])
    return None
