"""Command router and the stdin -> stdout execution loop."""

import sys

from parser import tokenize, valid_id, is_int_token, parse_int
from store import Store
from history import History, handle_undo
import mutations
import query
import ranking
import analytics


def dispatch(store, hist, tokens):
    cmd = tokens[0]
    args = tokens[1:]
    if cmd == "ADD":
        return mutations.add(store, hist, args)
    if cmd == "UPDATE":
        return mutations.update(store, hist, args)
    if cmd == "DEL":
        return mutations.delete(store, hist, args)
    if cmd == "UNDO":
        if len(args) != 0:
            return ["ERR SYNTAX"]
        return handle_undo(store, hist)
    if cmd == "LIST":
        return query.list_bodies(store, args)
    if cmd == "TOPK":
        return ranking.topk(store, args)
    if cmd == "SIM":
        return simulate(store, args)
    if cmd == "PATH":
        return path_of(store, args)
    if cmd == "WINDOW":
        return query.window(store, args)
    if cmd == "STATS":
        if len(args) != 0:
            return ["ERR SYNTAX"]
        return analytics.stats(store)
    return ["ERR UNKNOWN_CMD"]


def simulate(store, args):
    if len(args) != 2:
        return ["ERR SYNTAX"]
    bid = args[0]
    if not valid_id(bid):
        return ["ERR BAD_ID"]
    body = store.get(bid)
    if body is None:
        return ["ERR NOT_FOUND"]
    days = parse_days(args[1])
    if days is None:
        return ["ERR BAD_VALUE"]
    orbits = days // body.orbit
    rem = days % body.orbit
    phase = (rem * 360) // body.orbit
    return ["OK SIM %s orbits=%d rem=%d phase=%d" % (bid, orbits, rem, phase)]


def parse_days(tok):
    if not is_int_token(tok):
        return None
    value = parse_int(tok)
    if value is None or value < 0:
        return None
    return value


def path_of(store, args):
    if len(args) != 1:
        return ["ERR SYNTAX"]
    bid = args[0]
    if not valid_id(bid):
        return ["ERR BAD_ID"]
    if not store.has(bid):
        return ["ERR NOT_FOUND"]
    chain = store.chain(bid)
    if chain is None:
        return ["ERR CYCLE"]
    return ["OK PATH %s depth=%d chain=%s" % (bid, len(chain) - 1, ">".join(chain))]


def main():
    store = Store()
    hist = History()
    for raw in sys.stdin:
        tokens = tokenize(raw)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            break
        for line in dispatch(store, hist, tokens):
            print(line)
    return 0


if __name__ == "__main__":
    sys.exit(main())
