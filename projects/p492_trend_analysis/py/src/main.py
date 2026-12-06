import sys

from analytics import category_report, global_report
from history import History, undo
from mutations import do_add, do_delete, do_update, do_view
from parser import SCORE_MAX, classify_int, tokenize, valid_category
from query import dense_rank, match_count, range_scan
from ranking import parse_topk, top_rows, trend_of
from store import new_store


def handle_range(store, args):
    if len(args) != 2:
        return "ERR ARGS"
    status, lo = classify_int(args[0], 0, SCORE_MAX)
    if status == "bad":
        return "ERR ARGS"
    if status == "range":
        return "ERR RANGE"
    hstatus, hi = classify_int(args[1], 0, SCORE_MAX)
    if hstatus == "bad":
        return "ERR ARGS"
    if hstatus == "range":
        return "ERR RANGE"
    if lo > hi:
        return "ERR RANGE"
    rows = range_scan(store, lo, hi)
    lines = ["RANGE " + str(match_count(rows))]
    for item in rows:
        lines.append("ITEM " + item["id"] + " " + str(item["score"]))
    lines.append("END")
    return "\n".join(lines)


def handle_topn(store, args):
    if len(args) != 1:
        return "ERR ARGS"
    status, k = parse_topk(args[0])
    if status == "bad":
        return "ERR ARGS"
    if status == "range":
        return "ERR RANGE"
    rows = top_rows(store, k)
    ranks = dense_rank(rows, trend_of)
    lines = []
    for idx in range(len(rows)):
        item = rows[idx]
        lines.append("TOP " + str(ranks[idx]) + " " + item["id"] + " " + str(trend_of(item)))
    lines.append("END " + str(len(rows)))
    return "\n".join(lines)


def handle_cat(store, args):
    if len(args) != 1:
        return "ERR ARGS"
    if not valid_category(args[0]):
        return "ERR CAT"
    return category_report(store, args[0])


def handle(store, hist, tokens):
    cmd = tokens[0]
    args = tokens[1:]
    if cmd == "ADD":
        return do_add(store, hist, args)
    elif cmd == "UPD":
        return do_update(store, hist, args)
    elif cmd == "VIEW":
        return do_view(store, hist, args)
    elif cmd == "DEL":
        return do_delete(store, hist, args)
    elif cmd == "UNDO":
        if len(args) != 0:
            return "ERR ARGS"
        return undo(store, hist)
    elif cmd == "TOPN":
        return handle_topn(store, args)
    elif cmd == "CAT":
        return handle_cat(store, args)
    elif cmd == "RANGE":
        return handle_range(store, args)
    elif cmd == "STATS":
        if len(args) != 0:
            return "ERR ARGS"
        return global_report(store)
    return "ERR CMD"


def run(stream):
    store = new_store()
    hist = History()
    for line in stream:
        tokens = tokenize(line)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            if len(tokens) > 1:
                print("ERR ARGS")
                continue
            print("BYE")
            return 0
        print(handle(store, hist, tokens))
    return 0


def main():
    code = run(sys.stdin)
    sys.exit(code)


if __name__ == "__main__":
    main()
