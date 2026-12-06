"""stdin -> stdout command router for the QuickBite Plus engine."""

import sys

import mutations
import query
from analytics import stats_lines
from history import History
from parser import arity, check_int, tokenize, valid_token
from store import Store


def dispatch(store, journal, toks):
    cmd = toks[0]
    if cmd == "ADD_RESTAURANT":
        if not arity(toks, 6, 6):
            return ["ERR ARGS"]
        err, line, payload = mutations.add_restaurant(store, toks)
        if err is not None:
            return ["ERR " + err]
        journal.record("RESTAURANT", toks[1], payload)
        return [line]
    if cmd == "ADD_DISH":
        if not arity(toks, 7, 7):
            return ["ERR ARGS"]
        err, line, payload = mutations.add_dish(store, toks)
        if err is not None:
            return ["ERR " + err]
        journal.record("DISH", toks[1], payload)
        return [line]
    if cmd == "ADD_USER":
        if not arity(toks, 5, 5):
            return ["ERR ARGS"]
        err, line, payload = mutations.add_user(store, toks)
        if err is not None:
            return ["ERR " + err]
        journal.record("USER", toks[1], payload)
        return [line]
    if cmd == "ORDER":
        if not arity(toks, 6, 6):
            return ["ERR ARGS"]
        err, line, payload = mutations.place_order(store, toks)
        if err is not None:
            return ["ERR " + err]
        journal.record("ORDER", toks[1], payload)
        return [line]
    if cmd == "CANCEL":
        if not arity(toks, 2, 2):
            return ["ERR ARGS"]
        err, line, payload = mutations.cancel_order(store, toks)
        if err is not None:
            return ["ERR " + err]
        journal.record("CANCEL", toks[1], payload)
        return [line]
    if cmd == "MENU":
        if not arity(toks, 2, 4):
            return ["ERR ARGS"]
        if not valid_token(toks[1]):
            return ["ERR BAD_ID"]
        max_price = 99999
        limit = 50
        if len(toks) >= 3:
            err, max_price = check_int(toks[2], 0, 99999)
            if err is not None:
                return ["ERR " + err]
        if len(toks) == 4:
            err, limit = check_int(toks[3], 1, 50)
            if err is not None:
                return ["ERR " + err]
        if store.restaurant(toks[1]) is None:
            return ["ERR NO_RESTAURANT"]
        rows, count = query.menu_lines(store, toks[1], max_price, limit)
        return rows + ["END %d" % count]
    if cmd == "RECOMMEND":
        if not arity(toks, 3, 3):
            return ["ERR ARGS"]
        if not valid_token(toks[1]):
            return ["ERR BAD_ID"]
        err, k = check_int(toks[2], 1, 20)
        if err is not None:
            return ["ERR " + err]
        user = store.user(toks[1])
        if user is None:
            return ["ERR NO_USER"]
        rows, count = query.recommend_lines(store, user, k)
        return rows + ["END %d" % count]
    if cmd == "KIT":
        if not arity(toks, 4, 4):
            return ["ERR ARGS"]
        if not valid_token(toks[1]):
            return ["ERR BAD_ID"]
        err, weeks = check_int(toks[2], 1, 8)
        if err is not None:
            return ["ERR " + err]
        err, budget = check_int(toks[3], 0, 1000000)
        if err is not None:
            return ["ERR " + err]
        if store.user(toks[1]) is None:
            return ["ERR NO_USER"]
        rows, tail = query.kit_lines(store, weeks, budget)
        return rows + [tail]
    if cmd == "STATS":
        if not arity(toks, 1, 1):
            return ["ERR ARGS"]
        rows, count = stats_lines(store, journal)
        return rows
    if cmd == "UNDO":
        if not arity(toks, 1, 1):
            return ["ERR ARGS"]
        err, line = journal.undo(store)
        if err is not None:
            return ["ERR " + err]
        return [line]
    return ["ERR UNKNOWN"]


def main():
    store = Store()
    journal = History()
    for raw in sys.stdin:
        toks = tokenize(raw)
        if len(toks) == 0:
            continue
        if toks[0] == "QUIT":
            break
        for line in dispatch(store, journal, toks):
            print(line)
    return 0


if __name__ == "__main__":
    sys.exit(main())
