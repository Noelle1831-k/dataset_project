"""Stat Tracker command dispatcher and stdin-to-stdout execution loop."""

import sys

from parser import InputError, parse_line
from store import Store
from history import History
from mutations import add_player, update_player, delete_player, reset_state, perform_undo
from query import query_range
from ranking import rank_players
from analytics import format_stats


def dispatch(store, history, command, args):
    if command == "INIT":
        return [reset_state(store, history, args)]
    if command == "ADD":
        return [add_player(store, history, args)]
    if command == "UPDATE":
        return [update_player(store, history, args)]
    if command == "DEL":
        return [delete_player(store, history, args)]
    if command == "UNDO":
        return [perform_undo(store, history, args)]
    if command == "QUERY":
        return query_range(store, args)
    if command == "RANK":
        return rank_players(store, args)
    if command == "STATS":
        return format_stats(store, args)
    if command == "QUIT":
        if len(args) != 0:
            raise InputError("ERR SYNTAX")
        return ["__QUIT__"]
    raise InputError("ERR SYNTAX")


def run():
    store = Store()
    history = History()
    for raw_line in sys.stdin:
        try:
            parsed = parse_line(raw_line)
            if parsed is None:
                continue
            command, args = parsed
            output = dispatch(store, history, command, args)
            if output and output[0] == "__QUIT__":
                break
            for line in output:
                print(line)
        except InputError as error:
            print(error.code)
    return 0


if __name__ == "__main__":
    sys.exit(run())
