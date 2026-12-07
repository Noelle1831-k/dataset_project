"""stdin -> stdout command loop for the Data Correlator engine."""

import sys

from parser import ERR_UNKNOWN, tokenize
from store import Store
from history import History
import mutations
import query
import ranking
import analytics


def dispatch(store, hist, toks):
    name = toks[0].upper()
    if name == "CREATE":
        return mutations.handle_create(store, hist, toks)
    if name == "ADD":
        return mutations.handle_add(store, hist, toks)
    if name == "DEL":
        return mutations.handle_del(store, hist, toks)
    if name == "UNDO":
        return mutations.handle_undo(store, hist, toks)
    if name == "RANGE":
        return query.handle_range(store, toks)
    if name == "LIST":
        return query.handle_list(store, toks)
    if name == "CORR":
        return analytics.handle_corr(store, toks)
    if name == "STATS":
        return analytics.handle_stats(store, toks)
    if name == "TOP":
        return ranking.handle_top(store, toks)
    return ERR_UNKNOWN


def run(lines):
    store = Store()
    hist = History()
    for raw in lines:
        line = raw.strip()
        if not line:
            continue
        toks = tokenize(line)
        if not toks:
            continue
        head = toks[0].upper()
        if head == "QUIT":
            break
        print(dispatch(store, hist, toks))


def main():
    data = sys.stdin.read()
    run(data.splitlines())


if __name__ == "__main__":
    main()
