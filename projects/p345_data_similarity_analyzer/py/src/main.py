"""Command router and the stdin -> stdout execution loop."""

import sys

from parser import is_valid_id, parse_metric, split_line
from store import Store
from history import History
from mutations import do_add, do_del, do_merge
from query import do_get, do_list
from ranking import do_near
from analytics import sim_score, build_stats


def handle_sim(store, args):
    if len(args) != 3:
        return ["ERR SYNTAX"]
    left_id = args[0]
    right_id = args[1]
    if not is_valid_id(left_id) or not is_valid_id(right_id):
        return ["ERR ARG"]
    metric = parse_metric(args[2])
    if metric is None:
        return ["ERR ARG"]
    left = store.get(left_id)
    right = store.get(right_id)
    if left is None or right is None:
        return ["ERR NOENT"]
    score = sim_score(left, right, metric)
    return ["SIM %s %s %s %d" % (metric, left_id, right_id, score)]


def handle(store, history, words):
    verb = words[0]
    args = words[1:]
    if verb == "ADD":
        return do_add(store, history, args)
    elif verb == "DEL":
        return do_del(store, history, args)
    elif verb == "GET":
        return do_get(store, args)
    elif verb == "LIST":
        return do_list(store, args)
    elif verb == "MERGE":
        return do_merge(store, history, args)
    elif verb == "SIM":
        return handle_sim(store, args)
    elif verb == "NEAR":
        return do_near(store, args)
    elif verb == "UNDO":
        if len(args) != 0:
            return ["ERR SYNTAX"]
        return history.undo(store)
    elif verb == "STATS":
        if len(args) != 0:
            return ["ERR SYNTAX"]
        return build_stats(store)
    else:
        return ["ERR UNKNOWN"]


def run():
    store = Store()
    history = History()
    for line in sys.stdin:
        words = split_line(line)
        if len(words) == 0:
            continue
        if words[0] == "QUIT":
            break
        for out_line in handle(store, history, words):
            print(out_line)
    return 0


if __name__ == "__main__":
    sys.exit(run())
