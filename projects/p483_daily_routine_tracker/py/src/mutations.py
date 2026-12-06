"""State transitions: create, update, delete and habit logging."""

from history import UndoEmpty
from parser import AppError, need_args, parse_id, parse_int, parse_name, parse_status
from store import Routine


def add(store, history, argv):
    need_args(argv, 5)
    rid = parse_id(argv[0])
    name = parse_name(argv[1])
    duration = parse_int(argv[2], 1, 1440)
    priority = parse_int(argv[3], 1, 5)
    energy = parse_int(argv[4], 1, 100)
    if store.has(rid):
        raise AppError("ERR DUP")
    history.record("ADD", store)
    store.insert(Routine(rid, name, duration, priority, energy))
    return "OK ADD " + rid


def update(store, history, argv):
    need_args(argv, 4)
    item = store.get(argv[0])
    duration = parse_int(argv[1], 1, 1440)
    priority = parse_int(argv[2], 1, 5)
    energy = parse_int(argv[3], 1, 100)
    history.record("UPD", store)
    item.duration = duration
    item.priority = priority
    item.energy = energy
    store.touch()
    return "OK UPD " + item.rid


def delete(store, history, argv):
    need_args(argv, 1)
    item = store.get(argv[0])
    history.record("DEL", store)
    store.remove(item.rid)
    return "OK DEL " + item.rid


def log(store, history, argv):
    need_args(argv, 3)
    item = store.get(argv[0])
    completed = parse_status(argv[1])
    actual = parse_int(argv[2], 0, 1440)
    history.record("LOG", store)
    if completed:
        item.ok += 1
        item.streak += 1
        item.total_min += actual
    else:
        item.skip += 1
        item.streak = 0
    return "OK LOG " + item.rid + " " + str(item.streak)


def undo(store, history):
    try:
        label = history.undo(store)
    except UndoEmpty:
        raise AppError("ERR EMPTY")
    return "OK UNDO " + label
