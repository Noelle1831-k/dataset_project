"""Stdin-driven command router and execution loop for the tracker."""

import sys

import analytics
import history
import mutations
import query
import ranking
from parser import MAX_CATEGORY_LEN, MAX_ID_LEN, MAX_NAME_LEN, is_ident, parse_int, tokenize
from store import Store

TOP_LIMIT = 100


def optional_category(tokens):
    if len(tokens) == 1:
        return True, None
    if len(tokens) != 2:
        return False, None
    if not is_ident(tokens[1], MAX_CATEGORY_LEN):
        return False, None
    return True, tokens[1]


def dispatch(store, tokens):
    verb = tokens[0]
    if verb == "ADD":
        return [mutations.do_add(store, tokens)]
    if verb == "LOG":
        return [mutations.do_log(store, tokens)]
    if verb == "SET":
        return [mutations.do_set(store, tokens)]
    if verb == "DEL":
        return [mutations.do_del(store, tokens)]
    if verb == "UNDO":
        if len(tokens) != 1:
            return ["ERR ARGS"]
        return [history.undo(store)]
    if verb == "TOP":
        if len(tokens) < 2 or len(tokens) > 3:
            return ["ERR ARGS"]
        k = parse_int(tokens[1])
        if k is None:
            return ["ERR ARGS"]
        if k < 1 or k > TOP_LIMIT:
            return ["ERR RANGE"]
        category = None
        if len(tokens) == 3:
            if not is_ident(tokens[2], MAX_CATEGORY_LEN):
                return ["ERR ARGS"]
            category = tokens[2]
        return ranking.top_lines(store, k, category)
    if verb == "LIST":
        ok, category = optional_category(tokens)
        if not ok:
            return ["ERR ARGS"]
        return query.list_lines(store, category)
    if verb == "SEARCH":
        if len(tokens) != 2:
            return ["ERR ARGS"]
        term = tokens[1]
        if not is_ident(term, MAX_NAME_LEN):
            return ["ERR ARGS"]
        return query.search_lines(store, term)
    if verb == "STATS":
        if len(tokens) != 1:
            return ["ERR ARGS"]
        return [analytics.stats_line(store)]
    if verb == "QUIT":
        if len(tokens) != 1:
            return ["ERR ARGS"]
        return None
    return ["ERR CMD"]


def main():
    store = Store()
    data = sys.stdin.buffer.read().decode("utf-8", "replace")
    for raw in data.split("\n"):
        tokens = tokenize(raw)
        if len(tokens) == 0:
            continue
        result = dispatch(store, tokens)
        if result is None:
            break
        for row in result:
            print(row)
    return 0


if __name__ == "__main__":
    sys.exit(main())
