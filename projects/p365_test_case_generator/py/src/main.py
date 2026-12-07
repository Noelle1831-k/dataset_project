"""Command router and stdin -> stdout execution loop."""
import sys

from parser import tokenize
from store import Store
from history import History
import mutations
import query
import ranking
import analytics

MUTATORS = {
    "SUITE": mutations.op_suite,
    "ADD": mutations.op_add,
    "UPD": mutations.op_upd,
    "DEL": mutations.op_del,
    "GEN": mutations.op_gen,
}


def commit(store, history, fn, tok):
    trial = store.clone()
    msg = fn(trial, tok)
    if msg.startswith("ERR"):
        return msg, store
    history.push(store, "MUT")
    return msg, trial


def do_undo(store, history):
    restored = history.undo(store)
    if restored is None:
        return "ERR STATE", store
    return "OK UNDO " + str(history.depth()), restored


def route(store, history, tok):
    cmd = tok[0]
    rest = tok[1:]
    if cmd in MUTATORS:
        return commit(store, history, MUTATORS[cmd], rest)
    if cmd == "UNDO":
        if rest:
            return "ERR ARG", store
        return do_undo(store, history)
    if cmd != "QUERY":
        return "ERR SYNTAX", store
    if len(rest) < 2:
        return "ERR ARG", store
    sub = rest[1]
    if sub == "LIST":
        return query.op_list(store, rest) + "", store
    if sub == "FIND":
        return query.op_find(store, rest) + "", store
    if sub == "TOP":
        return ranking.op_top(store, rest) + "", store
    if sub == "STATS":
        return analytics.op_stats(store, rest) + "", store
    if sub == "EXPORT":
        return analytics.op_export(store, rest) + "", store
    return "ERR MODE", store


def main():
    store = Store()
    history = History()
    for raw in sys.stdin:
        line = raw.rstrip("\n")
        if not line.strip():
            continue
        tok = tokenize(line)
        if tok[0] == "QUIT":
            break
        out, store = route(store, history, tok)
        if out:
            print(out)
    return 0


if __name__ == "__main__":
    sys.exit(main())
