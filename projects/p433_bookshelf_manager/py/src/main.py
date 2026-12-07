"""Command router and stdin-to-stdout execution loop."""

import sys

import parser as P
import store as S
import mutations as M
import history as H
import query
import analytics


def success_line(tokens, code):
    if code != "OK":
        return "ERR " + code
    if tokens[0] == "SHELF":
        return "OK SHELF " + tokens[1]
    return "OK %s %s" % (tokens[0], tokens[1])


def handle(store, hist, line):
    tokens = P.split_words(line)
    if not tokens:
        return []
    command = tokens[0]
    if command == "QUIT":
        return None
    if command in ("SHELF", "ADD", "UPDATE", "REMOVE"):
        if command == "SHELF":
            code = M.create_shelf(store, hist, tokens)
        elif command == "ADD":
            code = M.add_book(store, hist, tokens)
        elif command == "UPDATE":
            code = M.update_book(store, hist, tokens)
        else:
            code = M.remove_book(store, hist, tokens)
        return [success_line(tokens, code)]
    if command == "SEARCH":
        if len(tokens) != 4:
            return ["ERR ARG"]
        scope = tokens[1]
        if scope != "*" and not P.valid_name(scope):
            return ["ERR ARG"]
        if scope != "*" and store.find_shelf(scope) is None:
            return ["ERR SHELF"]
        low = P.parse_uint(tokens[2], 0, 100)
        if low is None:
            return ["ERR RATING"]
        high = P.parse_uint(tokens[3], 0, 10000)
        if high is None:
            return ["ERR PAGES"]
        return query.render(query.collect(store, scope, low, high))
    if command == "REPORT":
        if len(tokens) != 2:
            return ["ERR ARG"]
        scope = tokens[1]
        if scope != "*" and not P.valid_name(scope):
            return ["ERR ARG"]
        if scope != "*" and store.find_shelf(scope) is None:
            return ["ERR SHELF"]
        return [analytics.report(store, scope)]
    if command == "UNDO":
        if len(tokens) != 1:
            return ["ERR ARG"]
        if hist.undo(store):
            return ["OK UNDO"]
        return ["ERR HISTORY"]
    return ["ERR UNKNOWN"]


def run():
    store = S.Store()
    hist = H.History()
    for line in sys.stdin:
        result = handle(store, hist, line)
        if result is None:
            break
        for out in result:
            print(out)


if __name__ == "__main__":
    run()
