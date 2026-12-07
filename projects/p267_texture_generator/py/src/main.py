"""stdin -> stdout command router for the texture generator engine."""

import sys

from analytics import err, global_line
from history import History
from mutations import do_blend, do_fill, do_layer, do_noise, do_set, do_tile
from parser import parse_uint, tokenize
from query import hist_line, stats_line
from ranking import rank_line
from store import Store


def do_undo(store, history, args):
    if len(args) != 1:
        return err("BADARGS")
    count = parse_uint(args[0])
    if count is None or count < 1 or count > 100:
        return err("RANGE")
    if not history.can_undo(count):
        return err("STACK")
    done = history.undo(store, count)
    return "OK UNDO %d %d" % (done, history.depth())


def dispatch(store, history, tokens):
    name = tokens[0].upper()
    args = tokens[1:]
    if name == "LAYER":
        return do_layer(store, history, args)
    if name == "SET":
        return do_set(store, history, args)
    if name == "FILL":
        return do_fill(store, history, args)
    if name == "NOISE":
        return do_noise(store, history, args)
    if name == "BLEND":
        return do_blend(store, history, args)
    if name == "TILE":
        return do_tile(store, history, args)
    if name == "UNDO":
        return do_undo(store, history, args)
    if name == "STATS":
        if len(args) == 0:
            return global_line(store)
        if len(args) != 1:
            return err("BADARGS")
        layer = store.get(args[0])
        return stats_line(layer) if layer else err("NOENT")
    if name == "HIST":
        if len(args) != 1:
            return err("BADARGS")
        layer = store.get(args[0])
        return hist_line(layer) if layer else err("NOENT")
    if name == "RANK":
        if len(args) != 1:
            return err("BADARGS")
        limit = parse_uint(args[0])
        if limit is None or limit < 1 or limit > 1000:
            return err("RANGE")
        return rank_line(store, limit)
    return err("SYNTAX")


def run():
    store = Store()
    history = History()
    for raw in sys.stdin:
        tokens = tokenize(raw)
        if not tokens:
            continue
        if tokens[0].upper() == "QUIT":
            break
        print(dispatch(store, history, tokens))
    return 0


if __name__ == "__main__":
    sys.exit(run())
