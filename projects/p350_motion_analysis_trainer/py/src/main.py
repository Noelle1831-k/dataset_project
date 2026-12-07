"""Command router and stdin -> stdout execution loop."""

import sys

from analytics import format_drill, format_stats, plan_drill, summarize
from history import History
from mutations import add_record, delete_record, update_record
from parser import MAX_RECORDS, parse_budget, parse_frames, parse_id, parse_int
from parser import parse_score, parse_sport, tokenize, valid_athlete
from query import format_listing, scan_range
from ranking import format_ranking, top_k
from store import Store

ERR_ARGS = "ERR ARGS"


def handle_add(tokens, store, history):
    if len(tokens) != 6:
        return ERR_ARGS
    code, rid = parse_id(tokens[1])
    if code:
        return "ERR " + code
    if not valid_athlete(tokens[2]):
        return ERR_ARGS
    code, sport = parse_sport(tokens[3])
    if code:
        return "ERR " + code
    code, score = parse_score(tokens[4])
    if code:
        return "ERR " + code
    code, frames = parse_frames(tokens[5])
    if code:
        return "ERR " + code
    return add_record(store, history, rid, tokens[2], sport, score, frames)


def handle_update(tokens, store, history):
    if len(tokens) != 4:
        return ERR_ARGS
    code, rid = parse_id(tokens[1])
    if code:
        return "ERR " + code
    code, score = parse_score(tokens[2])
    if code:
        return "ERR " + code
    code, frames = parse_frames(tokens[3])
    if code:
        return "ERR " + code
    return update_record(store, history, rid, score, frames)


def handle_del(tokens, store, history):
    if len(tokens) != 2:
        return ERR_ARGS
    code, rid = parse_id(tokens[1])
    if code:
        return "ERR " + code
    return delete_record(store, history, rid)


def handle_query(tokens, store):
    if len(tokens) != 4:
        return [ERR_ARGS]
    code, sport = parse_sport(tokens[1])
    if code:
        return ["ERR " + code]
    code, lo = parse_score(tokens[2])
    if code:
        return ["ERR " + code]
    code, hi = parse_score(tokens[3])
    if code:
        return ["ERR " + code]
    if lo > hi:
        return ["ERR RANGE"]
    return format_listing(scan_range(store, sport, lo, hi))


def handle_rank(tokens, store):
    if len(tokens) < 2 or len(tokens) > 3:
        return [ERR_ARGS]
    ok, k = parse_int(tokens[1])
    if not ok:
        return ["ERR SYNTAX"]
    if k < 1 or k > MAX_RECORDS:
        return ["ERR RANGE"]
    sport = None
    if len(tokens) == 3:
        code, sport = parse_sport(tokens[2])
        if code:
            return ["ERR " + code]
    return format_ranking(top_k(store, k, sport))


def handle_stats(tokens, store):
    if len(tokens) < 1 or len(tokens) > 2:
        return [ERR_ARGS]
    if len(tokens) == 2:
        code, sport = parse_sport(tokens[1])
        if code:
            return ["ERR " + code]
        records = store.by_sport(sport)
    else:
        records = store.all_records()
    return [format_stats(summarize(records))]


def handle_drill(tokens, store):
    if len(tokens) != 3:
        return [ERR_ARGS]
    code, sport = parse_sport(tokens[1])
    if code:
        return ["ERR " + code]
    code, budget = parse_budget(tokens[2])
    if code:
        return ["ERR " + code]
    records = store.by_sport(sport)
    value, chosen = plan_drill(records, budget)
    return [format_drill(value, chosen)]


def handle(tokens, store, history):
    cmd = tokens[0].upper()
    if cmd == "ADD":
        return [handle_add(tokens, store, history)]
    if cmd == "UPDATE":
        return [handle_update(tokens, store, history)]
    if cmd == "DEL":
        return [handle_del(tokens, store, history)]
    if cmd == "UNDO":
        if len(tokens) != 1:
            return [ERR_ARGS]
        return [history.undo(store)]
    if cmd == "QUERY":
        return handle_query(tokens, store)
    if cmd == "RANK":
        return handle_rank(tokens, store)
    if cmd == "STATS":
        return handle_stats(tokens, store)
    if cmd == "DRILL":
        return handle_drill(tokens, store)
    return ["ERR UNKNOWN_CMD"]


def run(stream, store, history):
    lines = []
    for line in stream:
        tokens = tokenize(line)
        if not tokens:
            continue
        if tokens[0].upper() == "QUIT":
            break
        rows = handle(tokens, store, history)
        for row in rows:
            lines.append(row)
    return lines


def main():
    store = Store()
    history = History()
    lines = run(sys.stdin, store, history)
    for row in lines:
        print(row)
    return 0


if __name__ == "__main__":
    sys.exit(main())
