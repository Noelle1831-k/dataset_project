"""Command router and the stdin -> stdout execution loop for Gravity Speedway."""

import sys

from parser import arity_ok, emit, parse_int, tokenize
from store import RaceState
import analytics
import history
import mutations
import query
import ranking

MUTATORS = {
    "ADD": mutations.apply_add,
    "STEP": mutations.apply_step,
    "HAZARD": mutations.apply_hazard,
}

READERS = {
    "QUERY": query.apply_query,
    "LIST": query.apply_list,
    "RANK": ranking.apply_rank,
    "SCORE": mutations.apply_score,
    "STATS": analytics.apply_stats,
    "TRACK": query.apply_track,
}


def do_init(state, args):
    if not arity_ok(args, 2):
        return "ERR ARGS"
    length = parse_int(args[0])
    if length is None:
        return "ERR ARGS"
    energy = parse_int(args[1])
    if energy is None:
        return "ERR ARGS"
    if length < 1 or length > 100000:
        return "ERR RANGE"
    if energy < 1 or energy > 100000:
        return "ERR RANGE"
    state.reset(length, energy)
    return "OK INIT %d %d" % (length, energy)


def dispatch(state, line):
    tokens = tokenize(line)
    if not tokens:
        return []
    cmd = tokens[0].upper()
    args = tokens[1:]
    if cmd == "QUIT":
        return None
    if cmd == "INIT":
        return [do_init(state, args)]
    if not state.initialized:
        return ["ERR NOINIT"]
    if cmd == "UNDO":
        return [history.apply_undo(state, args)]
    handler = MUTATORS.get(cmd)
    if handler is not None:
        history.record(state, cmd)
        result = handler(state, args)
        if result.startswith("ERR"):
            history.discard(state)
        return [result]
    handler = READERS.get(cmd)
    if handler is not None:
        return handler(state, args)
    return ["ERR CMD"]


def run(stream):
    state = RaceState()
    for raw in stream:
        result = dispatch(state, raw.rstrip("\r\n"))
        if result is None:
            return 0
        if isinstance(result, list):
            for item in result:
                emit(item)
        else:
            emit(result)
    return 0


def main():
    return run(sys.stdin)


if __name__ == "__main__":
    sys.exit(main())
