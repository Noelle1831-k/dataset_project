"""Command router and stdin/stdout execution loop."""

import sys

from analytics import format_stats, stats
from history import History
from mutations import apply_add, apply_del, apply_set
from parser import parse_batch, parse_count, parse_filter, parse_rank
from query import filter_entries, list_ids
from ranking import format_rank, rank
from store import Store


def run_mutation(store, history, label, handler, parts):
    if history.batch_active:
        err = handler(store, parts)
        if err:
            return "ERR " + err
        history.note_batch()
        return "OK " + label + " " + parts[1]
    before = store.snapshot()
    err = handler(store, parts)
    if err:
        return "ERR " + err
    history.record(label, before, store.snapshot())
    return "OK " + label + " " + parts[1]


def dispatch(parts, store, history):
    cmd = parts[0]
    if cmd == "ADD":
        return run_mutation(store, history, "ADD", apply_add, parts)
    if cmd == "SET":
        return run_mutation(store, history, "SET", apply_set, parts)
    if cmd == "DEL":
        return run_mutation(store, history, "DEL", apply_del, parts)
    if cmd == "LIST":
        err, flt = parse_filter(parts)
        if err:
            return "ERR " + err
        ids = list_ids(store, flt[0], flt[1])
        if not ids:
            return "OK LIST 0"
        return "OK LIST " + str(len(ids)) + " " + " ".join(ids)
    if cmd == "RANK":
        err, arg = parse_rank(parts)
        if err:
            return "ERR " + err
        chosen = rank(store, arg[0], arg[1])
        return format_rank(chosen, arg[1])
    if cmd == "STATS":
        err, flt = parse_filter(parts)
        if err:
            return "ERR " + err
        return format_stats(stats(filter_entries(store, flt[0], flt[1])))
    if cmd == "BATCH":
        err, action = parse_batch(parts)
        if err:
            return "ERR " + err
        if action == "BEGIN":
            if not history.begin(store):
                return "ERR BATCH"
            return "OK BATCH BEGIN"
        if action == "COMMIT":
            count = history.commit(store)
            if count is None:
                return "ERR NO_BATCH"
            return "OK BATCH COMMIT " + str(count)
        count = history.rollback(store)
        if count is None:
            return "ERR NO_BATCH"
        return "OK BATCH ROLLBACK " + str(count)
    if cmd == "UNDO" or cmd == "REDO":
        if history.batch_active:
            return "ERR BATCH"
        err, count = parse_count(parts)
        if err:
            return "ERR " + err
        if cmd == "UNDO":
            done = history.undo(store, count)
            if done == 0:
                return "ERR NO_UNDO"
            return "OK UNDO " + str(done)
        done = history.redo(store, count)
        if done == 0:
            return "ERR NO_REDO"
        return "OK REDO " + str(done)
    if cmd == "HISTORY":
        if len(parts) != 1:
            return "ERR ARGS"
        undo_depth, redo_depth, last = history.status()
        return "OK HISTORY undo=" + str(undo_depth) + " redo=" + str(redo_depth) + " last=" + last
    return "ERR CMD"


def run_stream(lines):
    store = Store()
    history = History()
    outputs = []
    for raw in lines:
        line = raw.strip()
        if not line:
            continue
        parts = line.split()
        if parts[0] == "QUIT":
            break
        outputs.append(dispatch(parts, store, history))
    return outputs


def main():
    lines = sys.stdin.read().splitlines()
    for line in run_stream(lines):
        print(line)


if __name__ == "__main__":
    main()
