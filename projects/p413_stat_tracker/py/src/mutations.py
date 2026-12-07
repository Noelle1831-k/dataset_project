"""State-changing commands with validation-before-mutation ordering."""

from parser import InputError, MAX_ID, MAX_METRIC, parse_int, valid_name
from store import Store
from history import History


def _metrics(args, offset):
    if len(args) != offset + 3:
        raise InputError("ERR SYNTAX")
    values = []
    for token in args[offset:offset + 3]:
        values.append(parse_int(token, 0, MAX_METRIC))
    return values[0], values[1], values[2]


def add_player(store, history, args):
    if len(args) != 5:
        raise InputError("ERR SYNTAX")
    player_id = parse_int(args[0], 1, MAX_ID)
    if not valid_name(args[1]):
        raise InputError("ERR ARG")
    goals, assists, saves = _metrics(args, 2)
    if store.has(player_id):
        raise InputError("ERR DUP")
    history.record(store.snapshot())
    store.add(player_id, args[1], goals, assists, saves)
    return "OK ADD %d" % player_id


def update_player(store, history, args):
    if len(args) != 4:
        raise InputError("ERR SYNTAX")
    player_id = parse_int(args[0], 1, MAX_ID)
    goals, assists, saves = _metrics(args, 1)
    if not store.has(player_id):
        raise InputError("ERR ID")
    history.record(store.snapshot())
    store.update(player_id, goals, assists, saves)
    return "OK UPDATE %d" % player_id


def delete_player(store, history, args):
    if len(args) != 1:
        raise InputError("ERR SYNTAX")
    player_id = parse_int(args[0], 1, MAX_ID)
    if not store.has(player_id):
        raise InputError("ERR ID")
    history.record(store.snapshot())
    store.remove(player_id)
    return "OK DEL %d" % player_id


def reset_state(store, history, args):
    if len(args) != 0:
        raise InputError("ERR SYNTAX")
    store.reset()
    history.clear()
    return "OK INIT"


def perform_undo(store, history, args):
    if len(args) != 0:
        raise InputError("ERR SYNTAX")
    snapshot = history.undo()
    if snapshot is None:
        raise InputError("ERR UNDO")
    store.restore(snapshot)
    return "OK UNDO"
