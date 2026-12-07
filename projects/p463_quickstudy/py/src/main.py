"""QuickStudy stdin-to-stdout command router."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def dispatch(command, payload):
    if command == "ADD":
        return mutations.do_add(payload)
    if command == "UPDATE":
        return mutations.do_update(payload)
    if command == "DELETE":
        return mutations.do_delete(payload)
    if command == "SEARCH":
        return query.search(payload)
    if command == "TOP":
        return ranking.top(payload)
    if command == "PLAN":
        return ranking.plan(payload)
    if command == "STATS":
        if payload != "":
            return ["ERR SYNTAX"]
        return analytics.stats()
    if command == "UNDO":
        if payload != "":
            return ["ERR SYNTAX"]
        return history.undo()
    return ["ERR UNKNOWN"]


def run(text):
    store.reset()
    history.clear()
    lines = text.splitlines()
    for raw_line in lines:
        command, payload = parser.command_split(raw_line)
        if command == "":
            continue
        if command == "QUIT":
            break
        result = dispatch(command, payload)
        for line in result:
            print(line)


def main():
    data = sys.stdin.read()
    run(data)


if __name__ == "__main__":
    main()
