"""Command router and stdin/stdout execution loop."""

import sys

import parser
import store as store_mod
import mutations
import history
import query
import ranking
import analytics


def run_line(app_store, hist, tokens):
    cmd = parser.command_of(tokens)
    args = tokens[1:]
    if cmd == "LOAD" or cmd == "SAMPLE" or cmd == "SET" or cmd == "DEL":
        if cmd == "LOAD":
            code, text, inverse = mutations.do_load(app_store, args)
        elif cmd == "SAMPLE":
            code, text, inverse = mutations.do_sample(app_store, args)
        elif cmd == "SET":
            code, text, inverse = mutations.do_set(app_store, args)
        else:
            code, text, inverse = mutations.do_del(app_store, args)
        if code is not None:
            return "ERR " + code
        hist.push(inverse)
        return text
    if cmd == "QUERY":
        if len(args) != 3:
            return "ERR E_ARG"
        tid = args[0]
        if not parser.valid_track_id(tid):
            return "ERR E_ARG"
        track = app_store.get(tid)
        if track is None:
            return "ERR E_NOENT"
        low = parser.parse_ms(args[1])
        high = parser.parse_ms(args[2])
        if low is None or high is None:
            return "ERR E_ARG"
        if low > high:
            return "ERR E_RANGE"
        return query.format_range(tid, query.scan(track, low, high))
    if cmd == "STATS":
        if len(args) != 1:
            return "ERR E_ARG"
        tid = args[0]
        if not parser.valid_track_id(tid):
            return "ERR E_ARG"
        track = app_store.get(tid)
        if track is None:
            return "ERR E_NOENT"
        return analytics.format_stats(track)
    if cmd == "RANK":
        if len(args) != 1:
            return "ERR E_ARG"
        k = parser.parse_k(args[0])
        if k is None:
            return "ERR E_K"
        return ranking.format_rank(app_store, k)
    if cmd == "UNDO":
        if args:
            return "ERR E_ARG"
        if hist.empty():
            return "ERR E_UNDO"
        record = hist.pop()
        label = hist.label_of(record)
        if not hist.apply(app_store, record):
            return "ERR E_UNDO"
        return "OK UNDO " + label
    return "ERR E_CMD"


def run(stream):
    app_store = store_mod.Store()
    hist = history.History()
    for raw in stream:
        tokens = parser.tokenize(raw)
        if not tokens:
            continue
        head = tokens[0].upper()
        if head == "QUIT":
            break
        print(run_line(app_store, hist, tokens))
    return 0


if __name__ == "__main__":
    sys.exit(run(sys.stdin))
