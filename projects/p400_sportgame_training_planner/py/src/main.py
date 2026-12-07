"""Command router and stdin -> stdout execution loop."""

import sys

from analytics import render_state, render_stats
from history import History
from mutations import apply_mutation
from parser import (
    ERR_ARG,
    ERR_NOINIT,
    ERR_SYNTAX,
    arity,
    parse_bounded,
    parse_id,
    parse_name,
    tokenize,
)
from query import render_list
from ranking import render_top
from store import MAX_ITEM_NAME, MAX_CAPACITY, MIN_CAPACITY, Store

STATEFUL = ("ADD", "UPDATE", "DEL", "UNDO", "LIST", "TOP", "STATS", "STATE")


def dispatch(store, history, tokens):
    """Map one tokenized line to an output line (or a list of lines)."""
    cmd = tokens[0].upper()
    if cmd not in STATEFUL and cmd != "INIT":
        return ERR_SYNTAX
    if cmd == "INIT":
        if not arity(tokens, 4):
            return ERR_SYNTAX
        athlete = parse_name(tokens[1], MAX_ITEM_NAME)
        sport = parse_name(tokens[2], MAX_ITEM_NAME)
        capacity = parse_bounded(tokens[3], MIN_CAPACITY, MAX_CAPACITY)
        if athlete is None or sport is None or capacity is None:
            return ERR_ARG
        store.reset(athlete, sport, capacity)
        history.clear()
        return "OK INIT"
    if cmd == "STATS":
        if not arity(tokens, 1):
            return ERR_SYNTAX
        if not store.ready:
            return ERR_NOINIT
        return render_stats(store)
    if cmd == "STATE":
        if not arity(tokens, 1):
            return ERR_SYNTAX
        if not store.ready:
            return ERR_NOINIT
        return render_state(store)
    if cmd == "UNDO":
        if not arity(tokens, 1):
            return ERR_SYNTAX
        if not store.ready:
            return ERR_NOINIT
        return history.undo(store)
    if cmd == "LIST":
        if len(tokens) < 1 or len(tokens) > 2:
            return ERR_SYNTAX
        if not store.ready:
            return ERR_NOINIT
        min_cost = 0
        if len(tokens) == 2:
            min_cost = parse_bounded(tokens[1], 0, MAX_CAPACITY)
            if min_cost is None:
                return ERR_ARG
        return render_list(store, min_cost)
    if cmd == "TOP":
        if not arity(tokens, 2):
            return ERR_SYNTAX
        if not store.ready:
            return ERR_NOINIT
        limit = parse_bounded(tokens[1], 1, 1000)
        if limit is None:
            return ERR_ARG
        return render_top(store, limit)
    if cmd == "DEL":
        if not arity(tokens, 2):
            return ERR_SYNTAX
        if not store.ready:
            return ERR_NOINIT
        item_id = parse_id(tokens[1])
        if item_id is None:
            return ERR_ARG
        return apply_mutation(store, history, "DEL", (item_id,))
    if not arity(tokens, 5):
        return ERR_SYNTAX
    if not store.ready:
        return ERR_NOINIT
    if cmd == "ADD":
        name = parse_name(tokens[1], MAX_ITEM_NAME)
        args = (name, 0, 0, 0)
    else:
        item_id = parse_id(tokens[1])
        if item_id is None:
            return ERR_ARG
        name = None
        args = (item_id, 0, 0, 0)
    sets = parse_bounded(tokens[2], 1, 20)
    reps = parse_bounded(tokens[3], 1, 100)
    load = parse_bounded(tokens[4], 0, 500)
    if sets is None or reps is None or load is None:
        return ERR_ARG
    if cmd == "ADD":
        if name is None:
            return ERR_ARG
        return apply_mutation(store, history, "ADD", (name, sets, reps, load))
    return apply_mutation(store, history, "UPDATE", (args[0], sets, reps, load))


def main():
    store = Store()
    history = History()
    for raw in sys.stdin:
        tokens = tokenize(raw)
        if not tokens:
            continue
        if tokens[0].upper() == "QUIT":
            break
        result = dispatch(store, history, tokens)
        if result is None:
            continue
        if isinstance(result, list):
            for line in result:
                print(line)
        else:
            print(result)
    return 0


if __name__ == "__main__":
    sys.exit(main())
