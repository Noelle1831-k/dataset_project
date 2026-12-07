import sys

from parser import tokenize, upper_command
from store import State
from mutations import (handle_add, handle_init, handle_release,
                       handle_sign, handle_train)
from history import handle_undo
from query import handle_query
from ranking import handle_rank
from analytics import handle_stats


def dispatch(state, parts):
    command = upper_command(parts[0])
    if command == "INIT":
        return handle_init(state, parts)
    if command == "ADD":
        return handle_add(state, parts)
    if command == "SIGN":
        return handle_sign(state, parts)
    if command == "RELEASE":
        return handle_release(state, parts)
    if command == "TRAIN":
        return handle_train(state, parts)
    if command == "UNDO":
        return handle_undo(state, parts)
    if command == "QUERY":
        return handle_query(state, parts)
    if command == "RANK":
        return handle_rank(state, parts)
    if command == "STATS":
        return handle_stats(state, parts)
    return ["ERR UNKNOWN_CMD"]


def main():
    state = State()
    for raw_line in sys.stdin:
        parts = tokenize(raw_line)
        if not parts:
            continue
        command = upper_command(parts[0])
        if command == "QUIT" or command == "EOF":
            break
        result = dispatch(state, parts)
        for line in result:
            print(line)
    return 0


if __name__ == "__main__":
    sys.exit(main())
