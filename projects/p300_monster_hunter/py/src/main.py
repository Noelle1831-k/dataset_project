"""Command router and stdin -> stdout execution loop."""

import sys

import analytics
import mutations
import history
import query
import ranking
from parser import err, in_range, parse_args, tokenize
from store import MAX_CAPACITY, new_world, reset_world

def handle_init(world, tokens):
    args = parse_args(tokens, 1)
    if args is None:
        return err("ARGS")

    capacity = args[0]
    if not in_range(capacity, 1, MAX_CAPACITY):
        return err("RANGE")

    reset_world(world, capacity)
    return ["OK INIT %d" % capacity]


def handle_undo(world, tokens):
    args = parse_args(tokens, 1)
    if args is None:
        return err("ARGS")

    steps = args[0]
    if not in_range(steps, 0, 128):
        return err("RANGE")
    return history.rollback(world, steps)


def dispatch(world, tokens):
    """Route one tokenized line; every path returns a reply list."""
    command = tokens[0]

    if command == "INIT":
        return handle_init(world, tokens)
    if command == "QUIT":
        return []

    if not world.inited:
        return err("NOINIT")

    if command == "ADD":
        return mutations.handle_add(world, tokens)
    if command == "TRACK":
        return mutations.handle_track(world, tokens)
    if command == "STRIKE":
        return mutations.handle_strike(world, tokens)
    if command == "ESCAPE":
        return mutations.handle_escape(world, tokens)
    if command == "UNDO":
        return handle_undo(world, tokens)
    if command == "QUERY":
        return query.handle_query(world, tokens)
    if command == "RANK":
        return ranking.handle_rank(world, tokens)
    if command == "STATS":
        return analytics.handle_stats(world, tokens)
    return err("UNKNOWN")


def run_lines(lines):
    world = new_world()
    output = []
    for line in lines:
        tokens = tokenize(line)
        if len(tokens) == 0:
            continue
        if tokens[0] == "QUIT":
            break
        output.extend(dispatch(world, tokens))
    return output


def main():
    text = sys.stdin.read()
    for line in run_lines(text.splitlines()):
        print(line)
    return 0


if __name__ == "__main__":
    sys.exit(main())
