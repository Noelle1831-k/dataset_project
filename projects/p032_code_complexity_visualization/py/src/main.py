"""Line-protocol dispatcher for code complexity analysis."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def execute(state, line):
    tokens = parser.tokenize(line)
    if not tokens:
        return []
    command = tokens[0].upper()
    if command == "ADD":
        return [mutations.add(state, tokens)]
    if command == "UPDATE":
        return [mutations.update(state, tokens)]
    if command == "DELETE":
        return [mutations.delete(state, tokens)]
    if command == "UNDO":
        if len(tokens) != 1:
            return ["ERR SYNTAX"]
        return [history.undo(state)]
    if command == "SHOW":
        return query.show(state, tokens)
    if command == "TOP":
        return ranking.top(state, tokens)
    if command == "STATS":
        return analytics.stats(state, tokens)
    return ["ERR SYNTAX"]


def main():
    state = store.new_state()
    for raw in sys.stdin:
        line = raw.rstrip("\r\n")
        tokens = parser.tokenize(line)
        if tokens and tokens[0].upper() == "QUIT":
            break
        for output in execute(state, line):
            print(output)
    return 0


if __name__ == "__main__":
    sys.exit(main())
