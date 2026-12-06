"""Command router and stdin to stdout execution loop for the mission engine."""

import sys
import os

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

from parser import (MAX_ENERGY, MAX_STEPS, MAX_TILES, arg_count,
                    bounded_int, parse_cmd, valid_id)
from store import create_mission
from mutations import advance, spawn, strike
from history import Journal, history_line, undo_line
from query import dispatch_query
from ranking import rank_lines, rank_summary
from analytics import state_line, stats_line


def handle_init(args):
    """INIT is the only verb legal before a mission exists."""
    if not arg_count(args, 2):
        return None, ["ERR ARGS"]
    tiles = bounded_int(args[0], 1, MAX_TILES)
    energy = bounded_int(args[1], 1, MAX_ENERGY)
    if tiles is None or energy is None:
        return None, ["ERR RANGE"]
    return create_mission(tiles, energy), ["OK INIT tiles=%d energy=%d" % (tiles, energy)]


def dispatch(mission, journal, verb, args):
    """Translate one verb into zero or more output lines."""
    if verb == "SPAWN":
        if not arg_count(args, 4):
            return ["ERR ARGS"]
        if not valid_id(args[0]):
            return ["ERR ARGS"]
        pos = bounded_int(args[1], 0, MAX_TILES)
        pri = bounded_int(args[2], 1, 5)
        armor = bounded_int(args[3], 0, 100)
        if pos is None or pri is None or armor is None:
            return ["ERR RANGE"]
        journal.record(mission, "SPAWN")
        line, err = spawn(mission, args[0], pos, pri, armor)
        if err is not None:
            journal.frames.pop()
            return [err]
        return [line]
    if verb == "MOVE" or verb == "SNEAK":
        if not arg_count(args, 1):
            return ["ERR ARGS"]
        steps = bounded_int(args[0], -MAX_STEPS, MAX_STEPS)
        if steps is None:
            return ["ERR RANGE"]
        journal.record(mission, verb)
        line, err = advance(mission, steps, verb == "SNEAK")
        if err is not None:
            journal.frames.pop()
            return [err]
        return [line]
    if verb == "STRIKE":
        if not arg_count(args, 1):
            return ["ERR ARGS"]
        if not valid_id(args[0]):
            return ["ERR ARGS"]
        journal.record(mission, "STRIKE")
        line, err = strike(mission, args[0])
        if err is not None:
            journal.frames.pop()
            return [err]
        return [line]
    if verb == "UNDO":
        if not arg_count(args, 0):
            return ["ERR ARGS"]
        done = journal.rollback(mission)
        if done is None:
            return ["ERR NO_UNDO"]
        return [undo_line(mission, done)]
    if verb == "QUERY":
        if not arg_count(args, 1):
            return ["ERR ARGS"]
        body = dispatch_query(mission, args[0].lower())
        if body is None:
            return ["ERR BAD_QUERY"]
        head = "OK QUERY %s %s" % (args[0].lower(), body[0])
        return [head] + body[1:]
    if verb == "RANK":
        if not arg_count(args, 1):
            return ["ERR ARGS"]
        limit = bounded_int(args[0], 1, 1000)
        if limit is None:
            return ["ERR RANGE"]
        body = rank_lines(mission, limit)
        return ["OK RANK %s" % body[0]] + body[1:]
    if verb == "STATS":
        if not arg_count(args, 0):
            return ["ERR ARGS"]
        return [stats_line(mission)]
    if verb == "STATE":
        if not arg_count(args, 0):
            return ["ERR ARGS"]
        return [state_line(mission)]
    if verb == "HISTORY":
        if not arg_count(args, 0):
            return ["ERR ARGS"]
        return [history_line(journal)]
    if verb == "BEST":
        if not arg_count(args, 0):
            return ["ERR ARGS"]
        return [rank_summary(mission)]
    return ["ERR UNKNOWN"]


def run(stream):
    mission = None
    journal = Journal()
    for raw in stream:
        parsed = parse_cmd(raw)
        if parsed is None:
            continue
        verb, args = parsed
        if verb == "QUIT":
            print("BYE")
            return 0
        if verb == "INIT":
            fresh, lines = handle_init(args)
            for line in lines:
                print(line)
            if fresh is not None:
                mission = fresh
                journal = Journal()
            continue
        if mission is None:
            print("ERR NO_INIT")
            continue
        for line in dispatch(mission, journal, verb, args):
            print(line)
    return 0


if __name__ == "__main__":
    sys.exit(run(sys.stdin))
