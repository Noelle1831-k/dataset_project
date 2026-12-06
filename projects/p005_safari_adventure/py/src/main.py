import sys

from parser import tokenize
from store import new_engine
from mutations import cmd_add, cmd_init, cmd_photo, cmd_remove, cmd_track
from history import cmd_undo
from query import cmd_query


def dispatch(engine, tokens):
    command = tokens[0]
    if command == "INIT":
        return cmd_init(engine, tokens)
    if command == "ADD":
        return cmd_add(engine, tokens)
    if command == "TRACK":
        return cmd_track(engine, tokens)
    if command == "PHOTO":
        return cmd_photo(engine, tokens)
    if command == "REMOVE":
        return cmd_remove(engine, tokens)
    if command == "UNDO":
        return cmd_undo(engine, tokens)
    if command == "QUERY":
        return cmd_query(engine, tokens)
    return "ERR UNKNOWN"


def run():
    engine = new_engine()
    for line in sys.stdin:
        tokens = tokenize(line)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            break
        result = dispatch(engine, tokens)
        if result:
            print(result)


if __name__ == "__main__":
    run()
