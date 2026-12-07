"""stdin -> stdout command router for the CuisineConnect engine."""

import sys

from parser import (CommandError, parse_arity, parse_bounded, parse_enum,
                    parse_int, parse_name, parse_pair, parse_slot,
                    parse_status_filter, tokenize)
from store import DIETS, Store
from history import History
import mutations
import query
import ranking
import analytics

def handle_create(store, history, tokens):
    verb = tokens[0]
    if verb == "RESTAURANT":
        parse_arity(tokens, 5)
        rid = parse_bounded(tokens[1], 1, 9999)
        name = parse_name(tokens[2])
        capacity = parse_bounded(tokens[3], 1, 200)
        prep = parse_bounded(tokens[4], 0, 600)
        mutations.add_restaurant(store, history, rid, name, capacity, prep)
        return ["OK RESTAURANT %d" % rid]
    if verb == "DISH":
        parse_arity(tokens, 7)
        did = parse_bounded(tokens[1], 1, 99999)
        rid = parse_bounded(tokens[2], 1, 9999)
        name = parse_name(tokens[3])
        price = parse_bounded(tokens[4], 1, 100000)
        prep = parse_bounded(tokens[5], 1, 240)
        diet = parse_enum(tokens[6], DIETS)
        mutations.add_dish(store, history, did, rid, name, price, prep, diet)
        return ["OK DISH %d" % did]
    return None


def handle_order(store, history, tokens):
    if len(tokens) < 7:
        raise CommandError("SYNTAX")
    oid = parse_bounded(tokens[1], 1, 999999)
    rid = parse_bounded(tokens[2], 1, 9999)
    slot = parse_slot(tokens[3])
    mode = parse_enum(tokens[4], ["DELIVERY", "PICKUP"])
    count = parse_bounded(tokens[5], 1, 5)
    pairs = []
    for i in range(6, len(tokens)):
        pairs.append(parse_pair(tokens[i]))
    if count != len(pairs):
        raise CommandError("SYNTAX")
    mutations.add_order(store, history, oid, rid, slot, mode, pairs)
    return ["OK ORDER %d" % oid]


def handle_mutation(store, history, tokens):
    verb = tokens[0]
    if verb == "CUSTOM":
        parse_arity(tokens, 3)
        oid = parse_bounded(tokens[1], 1, 999999)
        code = parse_enum(tokens[2], ["EXTRA", "LESS", "SPICY", "NOSALT"])
        mutations.apply_custom(store, history, oid, code)
        return ["OK CUSTOM %d %s" % (oid, code)]
    if verb == "SCHEDULE":
        parse_arity(tokens, 3)
        oid = parse_bounded(tokens[1], 1, 999999)
        slot = parse_slot(tokens[2])
        mutations.schedule(store, history, oid, slot)
        return ["OK SCHEDULE %d %d" % (oid, slot)]
    if verb == "DEL":
        parse_arity(tokens, 2)
        oid = parse_bounded(tokens[1], 1, 999999)
        mutations.cancel(store, history, oid)
        return ["OK DEL %d" % oid]
    if verb == "UNDO":
        parse_arity(tokens, 1)
        kind, target = history.undo(store)
        return ["OK UNDO %s %d" % (kind, target)]
    return None


def handle_query(store, tokens):
    verb = tokens[0]
    if verb == "MENU":
        parse_arity(tokens, 2)
        return query.menu_report(store, parse_bounded(tokens[1], 1, 9999))
    if verb == "ORDERS":
        parse_arity(tokens, 3)
        rid = parse_bounded(tokens[1], 1, 9999)
        return query.orders_report(store, rid, parse_status_filter(tokens[2]))
    if verb == "RANK":
        parse_arity(tokens, 3)
        rid = parse_bounded(tokens[1], 1, 9999)
        return ranking.rank_report(store, rid, parse_bounded(tokens[2], 1, 500))
    if verb == "STATS":
        if len(tokens) > 2:
            raise CommandError("SYNTAX")
        rid = None
        if len(tokens) == 2:
            rid = parse_bounded(tokens[1], 1, 9999)
        return analytics.stats_report(store, rid)
    return None


def dispatch(store, history, tokens):
    verb = tokens[0]
    if verb in ("RESTAURANT", "DISH"):
        return handle_create(store, history, tokens)
    if verb == "ORDER":
        return handle_order(store, history, tokens)
    if verb in ("CUSTOM", "SCHEDULE", "DEL", "UNDO"):
        return handle_mutation(store, history, tokens)
    if verb in ("MENU", "ORDERS", "RANK", "STATS"):
        return handle_query(store, tokens)
    raise CommandError("UNKNOWN")


def run():
    store = Store()
    history = History()
    for raw in sys.stdin:
        tokens = tokenize(raw)
        if len(tokens) == 0:
            continue
        if tokens[0] == "QUIT":
            return 0
        try:
            lines = dispatch(store, history, tokens)
        except CommandError as err:
            print("ERR %s" % err.code)
            continue
        for line in lines:
            print(line)
    return 0


if __name__ == "__main__":
    sys.exit(run())
