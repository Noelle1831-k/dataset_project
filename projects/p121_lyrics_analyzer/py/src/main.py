"""Stdin->stdout command dispatcher for the lyrics corpus engine."""

import sys

from history import History, do_undo
from mutations import do_append, do_delete, do_load, do_update
from parser import split_fields, valid_id
from query import do_list
from ranking import do_rank, do_top
from analytics import stats_line
from store import Store


def do_stats(store, args):
    if len(args) != 1:
        return ["ERR ARGS"]
    sid = args[0]
    if not valid_id(sid):
        return ["ERR ID"]
    song = store.get(sid)
    if song is None:
        return ["ERR NOTFOUND"]
    return [stats_line(song)]


def handle(store, history, command, args):
    if command == "LOAD":
        return do_load(store, history, args)
    if command == "APPEND":
        return do_append(store, history, args)
    if command == "UPDATE":
        return do_update(store, history, args)
    if command == "DELETE":
        return do_delete(store, history, args)
    if command == "UNDO":
        return do_undo(store, history, args)
    if command == "LIST":
        return do_list(store, args)
    if command == "STATS":
        return do_stats(store, args)
    if command == "TOP":
        return do_top(store, args)
    if command == "RANK":
        return do_rank(store, args)
    return ["ERR CMD"]


def run():
    store = Store()
    history = History()
    for raw in sys.stdin:
        fields = split_fields(raw)
        if not fields:
            continue
        if fields[0] == "QUIT" or fields[0] == "EOF":
            break
        for line in handle(store, history, fields[0], fields[1:]):
            print(line)
    return 0


if __name__ == "__main__":
    sys.exit(run())
