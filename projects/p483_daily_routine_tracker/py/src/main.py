"""Command dispatcher and stdin -> stdout execution loop."""

import sys

from analytics import stats
from history import History
from mutations import add, delete, log, undo, update
from parser import AppError, tokenize
from query import list_lines, search
from ranking import plan, top
from store import Store


def dispatch(store, history, tokens):
    command = tokens[0]
    argv = tokens[1:]
    if command == "ADD":
        return [add(store, history, argv)]
    if command == "UPD":
        return [update(store, history, argv)]
    if command == "DEL":
        return [delete(store, history, argv)]
    if command == "LOG":
        return [log(store, history, argv)]
    if command == "UNDO":
        if argv:
            raise AppError("ERR ARGS")
        return [undo(store, history)]
    if command == "LIST":
        if argv:
            raise AppError("ERR ARGS")
        return list_lines(store)
    if command == "TOP":
        return [top(store, argv)]
    if command == "SEARCH":
        return [search(store, argv)]
    if command == "PLAN":
        return [plan(store, argv)]
    if command == "STATS":
        if argv:
            raise AppError("ERR ARGS")
        return [stats(store)]
    raise AppError("ERR SYNTAX")


def run(lines, out):
    store = Store()
    history = History()
    for raw in lines:
        tokens = tokenize(raw)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            break
        try:
            produced = dispatch(store, history, tokens)
        except AppError as err:
            out.append("ERR " + err.code.split()[1])
            continue
        for text in produced:
            out.append(text)
    return out


def main():
    data = sys.stdin.read()
    output = run(data.splitlines(), [])
    if output:
        sys.stdout.write("\n".join(output) + "\n")
    return 0


if __name__ == "__main__":
    sys.exit(main())
