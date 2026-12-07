"""State transitions for palettes and their ordered color entries."""

from parser import arity, parse_category, parse_hex, parse_note, parse_uint, valid_name
from store import make_color

PID_MIN = 1
PID_MAX = 999999


def create(store, toks):
    if not arity(toks, 3, 3):
        return (False, "ERR ARGS")
    pid = parse_uint(toks[1], PID_MIN, PID_MAX)
    if pid is None:
        return (False, "ERR ARGS")
    if not valid_name(toks[2]):
        return (False, "ERR ARGS")
    cat = parse_category(toks[3])
    if cat is None:
        return (False, "ERR CAT")
    if store.exists(pid):
        return (False, "ERR EXISTS")
    store.create(pid, toks[2], cat)
    return (True, "OK PALETTE %d" % pid)


def add(store, toks):
    if not arity(toks, 3, 3):
        return (False, "ERR ARGS")
    pid = parse_uint(toks[1], PID_MIN, PID_MAX)
    if pid is None:
        return (False, "ERR ARGS")
    pal = store.get(pid)
    if pal is None:
        return (False, "ERR NOENT")
    if parse_hex(toks[2]) is None:
        return (False, "ERR HEX")
    note = parse_note(toks[3])
    if note is None:
        return (False, "ERR NOTE")
    color = make_color(toks[2], note)
    pal["colors"].append(color)
    return (True, "OK ADD %d %d" % (pid, len(pal["colors"]) - 1))


def delete(store, toks):
    if not arity(toks, 2, 2):
        return (False, "ERR ARGS")
    pid = parse_uint(toks[1], PID_MIN, PID_MAX)
    index = parse_uint(toks[2], 0, PID_MAX)
    if pid is None or index is None:
        return (False, "ERR ARGS")
    pal = store.get(pid)
    if pal is None:
        return (False, "ERR NOENT")
    if index >= len(pal["colors"]):
        return (False, "ERR RANGE")
    del pal["colors"][index]
    return (True, "OK DEL %d %d" % (pid, index))


def move(store, toks):
    if not arity(toks, 3, 3):
        return (False, "ERR ARGS")
    pid = parse_uint(toks[1], PID_MIN, PID_MAX)
    src = parse_uint(toks[2], 0, PID_MAX)
    dst = parse_uint(toks[3], 0, PID_MAX)
    if pid is None or src is None or dst is None:
        return (False, "ERR ARGS")
    pal = store.get(pid)
    if pal is None:
        return (False, "ERR NOENT")
    size = len(pal["colors"])
    if src >= size or dst >= size:
        return (False, "ERR RANGE")
    color = pal["colors"].pop(src)
    pal["colors"].insert(dst, color)
    return (True, "OK MOVE %d %d" % (pid, dst))


def duplicate(store, toks):
    if not arity(toks, 2, 2):
        return (False, "ERR ARGS")
    pid = parse_uint(toks[1], PID_MIN, PID_MAX)
    index = parse_uint(toks[2], 0, PID_MAX)
    if pid is None or index is None:
        return (False, "ERR ARGS")
    pal = store.get(pid)
    if pal is None:
        return (False, "ERR NOENT")
    if index >= len(pal["colors"]):
        return (False, "ERR RANGE")
    clone = dict(pal["colors"][index])
    pal["colors"].insert(index + 1, clone)
    return (True, "OK DUP %d %d" % (pid, index + 1))


def dispatch(store, cmd, toks):
    if cmd == "PALETTE":
        return create(store, toks)
    if cmd == "ADD":
        return add(store, toks)
    if cmd == "DEL":
        return delete(store, toks)
    if cmd == "MOVE":
        return move(store, toks)
    if cmd == "DUP":
        return duplicate(store, toks)
    return (False, "ERR CMD")
