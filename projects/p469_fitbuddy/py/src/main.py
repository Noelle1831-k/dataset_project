"""Command router and stdin -> stdout execution loop."""

import sys

import analytics
import history
import mutations
import query
import ranking
from parser import parse_int, tokenize
from store import Store


def dispatch(store, tokens):
    """Route one tokenized command to its handler, returning output lines."""
    cmd = tokens[0]
    if cmd == "ADDEX":
        return mutations.add_exercise(store, tokens)
    if cmd == "UPDEX":
        return mutations.update_exercise(store, tokens)
    if cmd == "DELEX":
        return mutations.delete_exercise(store, tokens)
    if cmd == "SETGOAL":
        return mutations.set_goal(store, tokens)
    if cmd == "LOG":
        return mutations.log_session(store, tokens)
    if cmd == "PLAN":
        return ranking.build_plan(store, tokens)
    if cmd == "RANK":
        return ranking.rank_exercises(store, tokens)
    if cmd == "LIST":
        return query.list_command(store, tokens)
    if cmd == "STATS":
        return analytics.stats_command(store, tokens)
    if cmd == "UNDO":
        if len(tokens) != 2:
            return ["ERR ARG"]
        k = parse_int(tokens[1])
        if k is None:
            return ["ERR ARG"]
        if k < 1 or k > 20:
            return ["ERR RANGE"]
        done = history.undo(store, k)
        return ["UNDO " + str(done)]
    return ["ERR CMD"]


def run(lines):
    """Consume protocol lines; blank lines are ignored and QUIT stops."""
    store = Store()
    out = []
    for line in lines:
        tokens = tokenize(line)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            break
        for row in dispatch(store, tokens):
            out.append(row)
    return out


def main():
    """Entry point reading whole stdin, then printing buffered replies."""
    data = sys.stdin.read()
    for row in run(data.splitlines()):
        print(row)
    return 0


if __name__ == "__main__":
    sys.exit(main())
