"""ExpensePlanner stdin/stdout command dispatcher."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
from store import Store


def dispatch(command, store, undo_log):
    operation = command["op"]
    if operation == "ADD":
        return [mutations.add(store, command, undo_log)]
    if operation == "UPDATE":
        return [mutations.update(store, command, undo_log)]
    if operation == "DELETE":
        return [mutations.delete(store, command, undo_log)]
    if operation == "BUDGET":
        return [mutations.budget(store, command, undo_log)]
    if operation == "QUERY":
        return query.run_query(store, command)
    if operation == "TOP":
        return ranking.run_top(store, command)
    if operation == "REPORT":
        return analytics.run_report(store, command)
    if operation == "UNDO":
        reverted = history.undo(store, undo_log)
        if reverted is None:
            return ["ERR HISTORY_EMPTY"]
        return ["OK UNDO %s %s" % reverted]
    return ["ERR CMD"]


def main():
    store = Store()
    undo_log = history.History()
    for raw_line in sys.stdin:
        command = parser.parse_line(raw_line)
        if command["op"] == "EMPTY":
            continue
        if command["op"] == "QUIT":
            break
        if command["op"] == "ERROR":
            print(command["code"])
            continue
        for line in dispatch(command, store, undo_log):
            print(line)


if __name__ == "__main__":
    main()
