"""FitnessCoach command router and stdin to stdout execution loop."""

import sys

from parser import tokenize
from store import State
from mutations import cmd_ex, cmd_usr, cmd_log, cmd_del
from history import cmd_undo
from query import cmd_find
from ranking import cmd_plan
from analytics import cmd_stat


def dispatch(state, tokens):
    name = tokens[0]
    if name == "EX":
        return cmd_ex(state, tokens)
    if name == "USR":
        return cmd_usr(state, tokens)
    if name == "PLAN":
        return cmd_plan(state, tokens)
    if name == "LOG":
        return cmd_log(state, tokens)
    if name == "DEL":
        return cmd_del(state, tokens)
    if name == "UNDO":
        return cmd_undo(state, tokens)
    if name == "FIND":
        return cmd_find(state, tokens)
    if name == "STAT":
        return cmd_stat(state, tokens)
    return ["ERR CMD"]


def run(lines):
    state = State()
    for line in lines:
        tokens = tokenize(line)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            break
        try:
            output = dispatch(state, tokens)
        except Exception:
            output = ["ERR CMD"]
        for row in output:
            print(row)


def main():
    data = sys.stdin.read()
    run(data.splitlines())


if __name__ == "__main__":
    main()
