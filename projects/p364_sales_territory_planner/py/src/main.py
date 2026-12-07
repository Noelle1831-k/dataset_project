"""Sales Territory Planner stdin/stdout dispatcher."""

import sys

import analytics
import mutations
import query
import ranking
from history import History
from parser import InputError, decode_command
from store import Store


def execute(store, history, command, args):
    if command == "ADD":
        return [mutations.add(store, history, args)]
    if command == "ASSIGN":
        return [mutations.assign(store, history, args)]
    if command == "UPDATE":
        return [mutations.update(store, history, args)]
    if command == "RECORD":
        return [mutations.record(store, history, args)]
    if command == "DELETE":
        return [mutations.delete(store, history, args)]
    if command == "UNDO":
        if args:
            raise InputError("SYNTAX")
        return [mutations.undo(store, history)]
    if command == "LIST":
        rows = query.list_query(store, args)
        return rows + ["END LIST " + str(len(rows))]
    if command == "RANK":
        rows = ranking.rank_query(store, args)
        return rows + ["END RANK " + str(len(rows))]
    if command == "STATS":
        if args:
            raise InputError("SYNTAX")
        return analytics.stats_lines(store)
    raise InputError("SYNTAX")


def run(lines):
    store = Store()
    history = History()
    output = []
    for raw in lines:
        decoded = decode_command(raw)
        if decoded is None:
            continue
        command, args = decoded
        if command == "QUIT":
            break
        try:
            output.extend(execute(store, history, command, args))
        except InputError as error:
            output.append("ERR " + error.code)
    return output


def main():
    lines = sys.stdin.read().splitlines()
    for line in run(lines):
        print(line)


if __name__ == "__main__":
    main()
