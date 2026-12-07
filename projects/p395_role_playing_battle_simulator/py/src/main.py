"""Command dispatcher and stdin-to-stdout execution loop."""

import sys

from parser import ParseError, tokenize
from store import Battle
from history import History, undo
from mutations import add, update, delete, step
from query import query
from ranking import rank
from analytics import stats


def dispatch(battle, history, tokens):
    command = tokens[0]
    args = tokens[1:]
    if command == "ADD":
        return add(battle, history, args)
    if command == "UPDATE":
        return update(battle, history, args)
    if command == "DELETE":
        return delete(battle, history, args)
    if command == "STEP":
        return step(battle, history, args)
    if command == "QUERY":
        return query(battle, args)
    if command == "RANK":
        return rank(battle, args)
    if command == "STATS":
        return stats(battle, args)
    if command == "UNDO":
        return undo(battle, history, args)
    raise ParseError("ERR_CMD")


def run():
    battle = Battle()
    history = History()
    for raw in sys.stdin:
        tokens = tokenize(raw)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            if len(tokens) == 1:
                break
            print("ERR ARG_COUNT")
            continue
        try:
            output = dispatch(battle, history, tokens)
            if output:
                print(output)
        except ParseError as error:
            print(error.code)


if __name__ == "__main__":
    run()
