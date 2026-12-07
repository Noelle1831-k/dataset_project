"""Line-protocol dispatcher for the medical health tracker."""

import sys
from parser import split_line, parse_int
from store import State
import mutations
import history
import query
import ranking
import analytics


def run_command(state, tokens):
    command = tokens[0]
    rest = tokens[1:]
    if command == "ADD":
        return mutations.cmd_add(state, rest)
    if command == "UPDATE":
        return mutations.cmd_update(state, rest)
    if command == "DEL":
        return mutations.cmd_del(state, rest)
    if command == "UNDO":
        if len(rest) != 1:
            return "ERR ARG"
        amount = parse_int(rest[0])
        if amount is None:
            return "ERR ARG"
        return history.undo(state, amount)
    if command == "LIST":
        return query.cmd_list(state, rest)
    if command == "RANK":
        return ranking.cmd_rank(state, rest)
    if command == "STATS":
        return analytics.cmd_stats(state, rest)
    return "ERR CMD"


def main():
    state = State()
    for line in sys.stdin:
        tokens = split_line(line)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            break
        result = run_command(state, tokens)
        if isinstance(result, list):
            for output in result:
                print(output)
        else:
            print(result)


if __name__ == "__main__":
    main()
