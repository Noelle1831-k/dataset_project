"""Create, update and delete transitions with invariant checks."""

from parser import valid_name, expect_args
from store import (Record, coverage_bp, parse_positive, parse_bounded)
from history import push_entry, snapshot


def handle_add(store, history, args):
    if not expect_args(args, 4, 4):
        return ["ERR SYNTAX"]
    file_id = args[0]
    module = args[1]
    if not valid_name(file_id) or not valid_name(module):
        return ["ERR ARG"]
    total = parse_positive(args[2])
    if total < 0:
        return ["ERR ARG"]
    covered = parse_bounded(args[3], 0, total)
    if covered < 0:
        return ["ERR ARG"]
    if store.find(file_id) is not None:
        return ["ERR DOMAIN"]
    rec = Record(file_id, module, total, covered)
    store.insert(rec)
    push_entry(history, "ADD", file_id, None)
    return ["OK ADD " + file_id + " " + str(coverage_bp(total, covered))]


def handle_upd(store, history, args):
    if not expect_args(args, 2, 2):
        return ["ERR SYNTAX"]
    file_id = args[0]
    if not valid_name(file_id):
        return ["ERR ARG"]
    rec = store.find(file_id)
    if rec is None:
        return ["ERR DOMAIN"]
    covered = parse_bounded(args[1], 0, rec.total)
    if covered < 0:
        return ["ERR ARG"]
    push_entry(history, "UPD", file_id, snapshot(rec))
    rec.covered = covered
    return ["OK UPD " + file_id + " " + str(coverage_bp(rec.total, covered))]


def handle_del(store, history, args):
    if not expect_args(args, 1, 1):
        return ["ERR SYNTAX"]
    file_id = args[0]
    if not valid_name(file_id):
        return ["ERR ARG"]
    rec = store.remove(file_id)
    if rec is None:
        return ["ERR DOMAIN"]
    push_entry(history, "DEL", file_id, snapshot(rec))
    return ["OK DEL " + file_id]
