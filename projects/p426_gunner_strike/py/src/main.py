"""Command router and stdin -> stdout simulation loop."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def dispatch(state, tokens):
    command = tokens[0]
    args = tokens[1:]
    if command == "INIT":
        return mutations.do_init(state, args)
    if command == "SPAWN":
        return mutations.do_spawn(state, args)
    if command == "FIRE":
        return mutations.do_fire(state, args)
    if command == "MOVE":
        return mutations.do_move(state, args)
    if command == "UPGRADE":
        return mutations.do_upgrade(state, args)
    if command == "UNDO":
        if len(args) != 0:
            return "ERR ARG"
        return history.undo(state)
    if command == "STATE":
        if len(args) != 0:
            return "ERR ARG"
        return query.state_line(state)
    if command == "RANK":
        return ranking.rank_command(state, args)
    if command == "STATS":
        if len(args) != 0:
            return "ERR ARG"
        return analytics.stats_line(state)
    return "ERR CMD"


def run(stream):
    state = store.new_state()
    for raw in stream:
        tokens = parser.tokenize(raw)
        if len(tokens) == 0:
            continue
        if tokens[0] == "QUIT":
            break
        output = dispatch(state, tokens)
        if output is not None:
            print(output)
    return 0


def main():
    return run(sys.stdin)


if __name__ == "__main__":
    sys.exit(main())
