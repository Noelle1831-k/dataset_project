"""stdin -> stdout command dispatcher for the match simulation engine."""

import sys

import parser as prs
import store
import mutations
import history
import query
import ranking
import analytics


def handle(state, stack, line):
    tokens = prs.split_line(line)
    if len(tokens) == 0:
        return []
    command = prs.upper(tokens[0])
    args = tokens[1:]
    if command == "QUIT":
        return None
    if command == "INIT":
        error = mutations.init_match(state, args)
        if error is not None:
            return ["ERR " + error]
        history.reset(stack)
        return []
    if command == "SIGN":
        error = mutations.sign_player(state, args)
        return [] if error is None else ["ERR " + error]
    if command == "ACT":
        error = mutations.act_tick(state, args, stack)
        return [] if error is None else ["ERR " + error]
    if command == "UNDO":
        error = history.undo(state, stack)
        return [] if error is None else ["ERR " + error]
    if command == "STATE":
        if len(args) != 0:
            return ["ERR ARGS"]
        if not state["ready"]:
            return ["ERR NOINIT"]
        return [query.state_line(state)]
    if command == "QUERY":
        return query.query(state, args)
    if command == "RANK":
        return ranking.rank_command(state, args)
    if command == "STATS":
        return analytics.stats_command(state, args)
    return ["ERR UNKNOWN"]


def run(text):
    state = store.new_state()
    stack = []
    output = []
    for raw in text.splitlines():
        lines = handle(state, stack, raw)
        if lines is None:
            break
        for line in lines:
            output.append(line)
    return output


def main():
    text = sys.stdin.read()
    for line in run(text):
        print(line)


if __name__ == "__main__":
    main()
