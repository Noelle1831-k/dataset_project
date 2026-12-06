"""Command router and stdin -> stdout execution loop."""

import sys

from parser import tokenize, parse_int, split_row
from store import Store
from history import History, guarded_apply
from mutations import make_layer, crop, resize, rotate, adjust, annotate, apply_filter
from query import select, row_fields, full_fields
from ranking import top_k, rank_rows
from analytics import stats_row


def emit(line):
    sys.stdout.write(line + "\n")


def cmd_show(store, ident):
    layer = store.get(ident)
    if layer is None:
        return "NOENT"
    emit("SHOW " + " ".join(full_fields(layer)))
    return None


def cmd_query(store, tag, prefix):
    rows = select(store, tag, prefix)
    emit("QUERY " + str(len(rows)))
    for layer in rows:
        emit("row " + " ".join(row_fields(layer)))
    return None


def cmd_rank(store, k_tok):
    k = parse_int(k_tok)
    if k is None:
        return "BADARGS"
    ranked = top_k(store, k)
    emit("RANK " + str(len(ranked)))
    for row in rank_rows(ranked):
        emit("row " + " ".join(row))
    return None


def dispatch(store, history, parts):
    verb = parts[0]
    if verb == "SHOW" and len(parts) == 2:
        return cmd_show(store, parts[1])
    if verb == "QUERY" and len(parts) == 3:
        return cmd_query(store, parts[1], parts[2])
    if verb == "RANK" and len(parts) == 2:
        return cmd_rank(store, parts[1])
    if verb == "STATS" and len(parts) == 1:
        emit(stats_row(store))
        return None
    if verb == "UNDO" and len(parts) == 1:
        if not history.undo():
            return "EMPTY"
        return None
    ok, args = split_row(parts, 3)
    if verb == "LAYER" and ok:
        return guarded_apply(history, lambda: make_layer(store, args[0], args[1], args[2]))
    ok5, args5 = split_row(parts, 5)
    if verb == "CROP" and ok5:
        return guarded_apply(history, lambda: crop(store, args5[0], args5[1], args5[2], args5[3], args5[4]))
    if verb == "RESIZE" and ok:
        return guarded_apply(history, lambda: resize(store, args[0], args[1], args[2]))
    if verb == "ROTATE" and len(parts) == 3:
        return guarded_apply(history, lambda: rotate(store, parts[1], parts[2]))
    if verb == "ADJUST" and len(parts) == 4:
        return guarded_apply(history, lambda: adjust(store, parts[1], parts[2], parts[3]))
    if verb == "ANNOTATE" and len(parts) == 5:
        return guarded_apply(history, lambda: annotate(store, parts[1], parts[2], parts[3], parts[4]))
    if verb == "FILTER" and len(parts) == 3:
        return guarded_apply(history, lambda: apply_filter(store, parts[1], parts[2]))
    return "BADARGS" if verb in KNOWN else "UNKNOWN"


KNOWN = {
    "LAYER", "CROP", "RESIZE", "ROTATE", "ADJUST", "ANNOTATE", "FILTER",
    "UNDO", "SHOW", "QUERY", "RANK", "STATS",
}


def run(lines):
    store = Store()
    history = History(store)
    for raw in lines:
        parts = tokenize(raw)
        if len(parts) == 0:
            continue
        if parts[0] == "EOF" or parts[0] == "QUIT":
            if len(parts) == 1:
                break
        err = dispatch(store, history, parts)
        if err is not None:
            emit("ERR " + err)
    return 0


def main():
    data = sys.stdin.read()
    lines = data.split("\n")
    return run(lines)


if __name__ == "__main__":
    sys.exit(main())
