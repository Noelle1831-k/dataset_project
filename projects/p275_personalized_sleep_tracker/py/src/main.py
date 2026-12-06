"""stdin -> stdout dispatcher for the sleep-tracker protocol."""

import sys

from parser import tokenize
from store import World
from mutations import handle_del, handle_log, handle_upd, handle_user
from history import handle_undo
from query import handle_list
from ranking import handle_rank
from analytics import handle_rec, handle_stats

HANDLERS = {
    "USER": handle_user,
    "LOG": handle_log,
    "UPD": handle_upd,
    "DEL": handle_del,
    "UNDO": handle_undo,
    "LIST": handle_list,
    "STATS": handle_stats,
    "RANK": handle_rank,
    "REC": handle_rec,
}


def dispatch(world, line):
    toks = tokenize(line)
    if not toks:
        return True
    command = toks[0]
    if command == "EOF" or command == "QUIT":
        return False
    handler = HANDLERS.get(command)
    if handler is None:
        print("ERR UNKNOWN")
        return True
    handler(world, toks)
    return True


def run(text):
    world = World()
    for line in text.splitlines():
        if not dispatch(world, line):
            break


def main():
    run(sys.stdin.read())
    return 0


if __name__ == "__main__":
    sys.exit(main())
