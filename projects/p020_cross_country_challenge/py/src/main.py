"""Cross Country Challenge command dispatcher."""

import sys

from analytics import format_stats
from history import History
from mutations import add_vehicle, step_vehicle
from parser import parse_int, tokenize_line
from query import query_vehicle
from ranking import format_rank
from store import Race

COMMANDS = {"INIT", "ADD", "STEP", "UNDO", "QUERY", "RANK", "STATS", "QUIT"}


def handle_init(race, history, args):
    if len(args) != 1:
        return "ERR ARG_COUNT"
    track_len = parse_int(args[0], -1000000, 1000000)
    if track_len is None:
        return "ERR TYPE"
    if track_len < 1 or track_len > 1000000:
        return "ERR RANGE"
    if not history.push(race):
        return "ERR HISTORY_FULL"
    race.initialize(track_len)
    return "OK INIT %d" % track_len


def run():
    race = Race()
    history = History()
    for raw_line in sys.stdin:
        tokens = tokenize_line(raw_line)
        if tokens is None:
            print("ERR LINE")
            continue
        if len(tokens) == 0:
            continue
        command = tokens[0]
        args = tokens[1:]
        if command not in COMMANDS:
            print("ERR UNKNOWN_CMD")
            continue
        if command == "QUIT":
            print("BYE")
            break
        if command == "INIT":
            print(handle_init(race, history, args))
            continue
        if not race.initialized:
            print("ERR NO_INIT")
            continue
        if command == "ADD":
            print(add_vehicle(race, history, args))
        elif command == "STEP":
            print(step_vehicle(race, history, args))
        elif command == "UNDO":
            message, restored = history.undo(race, args)
            if restored is not None:
                race = restored
            print(message)
        elif command == "QUERY":
            print(query_vehicle(race, args))
        elif command == "RANK":
            print(format_rank(race, args))
        elif command == "STATS":
            if len(args) != 0:
                print("ERR ARG_COUNT")
            else:
                print(format_stats(race))
    return 0


if __name__ == "__main__":
    sys.exit(run())
