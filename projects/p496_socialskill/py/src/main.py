"""stdin -> stdout command loop for the SocialSkill engine."""

import sys

from parser import has_args, tokenize, upper_cmd
from store import State
from mutations import cmd_exercise, cmd_goal, cmd_log, cmd_user
from history import undo_last
from query import query_command
from ranking import rank_command


def dispatch(state, stack, tokens):
    cmd = upper_cmd(tokens[0])
    args = tokens[1:]
    if cmd == "USER":
        return cmd_user(state, stack, args)
    if cmd == "EXERCISE":
        return cmd_exercise(state, stack, args)
    if cmd == "LOG":
        return cmd_log(state, stack, args)
    if cmd == "GOAL":
        return cmd_goal(state, stack, args)
    if cmd == "QUERY":
        return query_command(state, args)
    if cmd == "RANK":
        return rank_command(state, args)
    if cmd == "UNDO":
        kind = undo_last(state, stack)
        if kind is None:
            return ["ERR EMPTY"]
        return ["UNDO " + kind]
    return ["ERR CMD"]


def run(stdin, stdout):
    state = State()
    stack = []
    for line in stdin:
        tokens = tokenize(line)
        if len(tokens) == 0:
            continue
        if upper_cmd(tokens[0]) == "QUIT":
            break
        for out in dispatch(state, stack, tokens):
            stdout.write(out + "\n")
    return 0


def main():
    return run(sys.stdin, sys.stdout)


if __name__ == "__main__":
    sys.exit(main())
