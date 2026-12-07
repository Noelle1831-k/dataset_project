"""Command router and stdin-to-stdout expedition loop."""

import sys

import analytics
import mutations
import parser
import query
import ranking
import store

KNOWN = {"INIT", "DIVE", "SCAN", "COLLECT", "UNDO", "QUERY", "RANK", "STATS", "QUIT"}


def execute(state, tokens):
    command = tokens[0]
    if command == "QUIT":
        if len(tokens) != 1:
            print("ERR ARG")
            return state, True
        return state, False
    if command == "INIT":
        if len(tokens) != 3:
            print("ERR ARG")
            return state, True
        oxygen = parser.parse_positive(tokens[1])
        capacity = parser.parse_positive(tokens[2])
        if oxygen is None or capacity is None:
            print("ERR ARG")
            return state, True
        state = mutations.init_command(oxygen, capacity)
        return state, True
    if command not in KNOWN:
        print("ERR CMD")
        return state, True
    if state is None:
        print("ERR NO_INIT")
        return state, True
    if command == "DIVE":
        if len(tokens) != 2:
            print("ERR ARG")
        else:
            mutations.dive_command(state, tokens[1])
    elif command == "SCAN":
        if len(tokens) != 1:
            print("ERR ARG")
        else:
            mutations.scan_command(state)
    elif command == "COLLECT":
        if len(tokens) != 2:
            print("ERR ARG")
        else:
            mutations.collect_command(state, tokens[1])
    elif command == "UNDO":
        if len(tokens) != 1:
            print("ERR ARG")
        else:
            history_undo(state)
    elif command == "QUERY":
        query.query_command(state, tokens[1:])
    elif command == "RANK":
        limit = parser.parse_count(tokens[1] if len(tokens) > 1 else None, 3)
        if len(tokens) > 2 or limit is None:
            print("ERR ARG")
        else:
            ranking.rank_command(state, limit, store.TREASURES)
    elif command == "STATS":
        if len(tokens) != 1:
            print("ERR ARG")
        else:
            analytics.stats_command(state)
    return state, True


def history_undo(state):
    import history
    history.undo_command(state)


def main():
    state = None
    for raw_line in sys.stdin:
        tokens = parser.split_line(raw_line)
        if not tokens:
            continue
        state, running = execute(state, tokens)
        if not running:
            break
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
