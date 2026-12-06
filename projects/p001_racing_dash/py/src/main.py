"""Command router and stdin -> stdout execution loop."""

import sys

from parser import DashError, tokenize, need_args
from store import World
from mutations import cmd_init, cmd_add_car, cmd_step, cmd_traffic, cmd_boost
from history import undo
from query import cmd_state, cmd_standings
from analytics import cmd_stats

HANDLERS = {
    "INIT": cmd_init,
    "ADD_CAR": cmd_add_car,
    "STEP": cmd_step,
    "TRAFFIC": cmd_traffic,
    "BOOST": cmd_boost,
    "STANDINGS": cmd_standings,
    "STATE": cmd_state,
    "STATS": cmd_stats,
}


def cmd_undo(world, args):
    need_args(args, 0)
    label = undo(world)
    return "OK UNDO " + label


HANDLERS["UNDO"] = cmd_undo


def dispatch(world, args):
    name = args[0].upper()
    handler = HANDLERS.get(name)
    if handler is None:
        return "ERR UNKNOWN"
    try:
        return handler(world, args[1:])
    except DashError as err:
        return err.code
    except Exception:
        return "ERR UNKNOWN"


def run(stream, emit):
    world = World()
    for raw in stream:
        args = tokenize(raw)
        if not args:
            continue
        if args[0].upper() == "QUIT":
            break
        text = dispatch(world, args)
        if text:
            emit(text)


def main():
    run(sys.stdin, print)


if __name__ == "__main__":
    main()
