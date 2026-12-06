"""Command dispatch and the stdin-to-stdout Warlords execution loop."""

import sys

import history
import mutations
import parser
import query
import ranking
import store


def dispatch(world, tokens):
    """Execute one tokenized command, returning output lines or a stop mark."""
    command = tokens[0]
    if command == "INIT":
        if len(tokens) != 1:
            return ["ERR ARGS"]
        store.clear_world(world)
        history.clear_history()
        return ["INIT"]
    if command == "ADD":
        ok, data = mutations.add_command(world, tokens)
    elif command == "BUILD":
        ok, data = mutations.build_command(world, tokens)
    elif command == "RAID":
        ok, data = mutations.raid_command(world, tokens)
    elif command == "UNDO":
        ok, data = history.undo_command(world, tokens)
    elif command == "QUERY":
        return query.query_command(world, tokens)[1]
    elif command == "RANK":
        return ranking.rank_command(world, tokens)[1]
    else:
        return ["ERR CMD"]
    if ok:
        return [data]
    return ["ERR " + data]


def run_stream(stream):
    """Consume input lines until EOF or an exact QUIT command."""
    world = store.new_world()
    for raw in stream:
        tokens = parser.tokenize(raw)
        if len(tokens) == 0:
            continue
        if tokens[0] == "QUIT":
            if len(tokens) == 1:
                break
            print("ERR ARGS")
            continue
        for line in dispatch(world, tokens):
            print(line)
    return 0


def main():
    """Entry point used by the Python reference executable."""
    return run_stream(sys.stdin)


if __name__ == "__main__":
    raise SystemExit(main())
