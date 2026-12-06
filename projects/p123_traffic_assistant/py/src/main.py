"""stdin/stdout dispatcher for the Traffic Assistant protocol."""

import sys

from parser import parse_command
from store import init_state
from mutations import command_road, command_flow, command_accident, command_quality, command_del
from history import undo_last
from query import command_route, command_list
from ranking import command_top
from analytics import command_stats


def dispatch(state, command, args):
    if command == "ROAD":
        return command_road(state, args)
    if command == "FLOW":
        return command_flow(state, args)
    if command == "ACCIDENT":
        return command_accident(state, args)
    if command == "QUALITY":
        return command_quality(state, args)
    if command == "DEL":
        return command_del(state, args)
    if command == "ROUTE":
        return command_route(state, args)
    if command == "TOP":
        return command_top(state, args)
    if command == "LIST":
        return command_list(state, args)
    if command == "STATS":
        return command_stats(state, args)
    if command == "UNDO":
        if args:
            return ["ERR ARGS"]
        return [undo_last(state)]
    return ["ERR CMD"]


def run():
    state = init_state()
    for raw in sys.stdin:
        parsed = parse_command(raw)
        if parsed is None:
            continue
        command, args = parsed
        if command == "QUIT":
            break
        try:
            output = dispatch(state, command, args)
        except Exception:
            output = ["ERR CMD"]
        for line in output:
            print(line)


if __name__ == "__main__":
    run()
