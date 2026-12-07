"""Stdin to stdout dispatcher for the party formation engine."""
import sys

from parser import K_MAX, K_MIN, parse_int, tokenize
from store import Store
from history import History, undo_command
from mutations import add_hero, delete_hero, update_hero
from query import query_command
from ranking import best_formation, breakdown
from analytics import eval_lines, stats_lines


def do_form(store, args):
    if len(args) != 1:
        return ["ERR ARGS"]
    ok, k = parse_int(args[0])
    if not ok or k < K_MIN or k > K_MAX:
        return ["ERR K"]
    found = best_formation(store, k)
    if found is None:
        return ["ERR NO_SOLUTION"]
    ids, info = found
    store.formation = ids
    store.formation_score = info["score"]
    return ["FORMATION %d %s" % (info["score"], " ".join(ids))]


def do_eval(store):
    if store.formation is None:
        return ["ERR NO_FORMATION"]
    chosen = []
    for hid in store.formation:
        hero = store.find(hid)
        if hero is None:
            return ["ERR NO_FORMATION"]
        chosen.append(hero)
    return eval_lines(breakdown(chosen))


def dispatch(store, history, tokens):
    verb = tokens[0]
    args = tokens[1:]
    if verb == "INIT":
        if args:
            return ["ERR ARGS"]
        store.reset()
        history.reset()
        return ["OK INIT"]
    if verb == "ADD":
        return add_hero(store, history, args)
    if verb == "UPD":
        return update_hero(store, history, args)
    if verb == "DEL":
        return delete_hero(store, history, args)
    if verb == "FORM":
        return do_form(store, args)
    if verb == "EVAL":
        if args:
            return ["ERR ARGS"]
        return do_eval(store)
    if verb == "UNDO":
        return undo_command(store, history, args)
    if verb == "QUERY":
        return query_command(store, args)
    if verb == "STATS":
        if args:
            return ["ERR ARGS"]
        return stats_lines(store)
    return ["ERR CMD"]


def run():
    store = Store()
    history = History()
    for line in sys.stdin:
        tokens = tokenize(line)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            print("BYE")
            return 0
        for out in dispatch(store, history, tokens):
            print(out)
    return 0


if __name__ == "__main__":
    sys.exit(run())
