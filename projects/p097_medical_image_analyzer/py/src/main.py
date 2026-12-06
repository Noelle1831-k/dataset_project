"""Command router and stdin->stdout execution loop."""

import sys
import os

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

from parser import tokenize, parse_int
from store import Store
import mutations
import history
import query
import ranking
import analytics

MAX_BATCH = 64


def dispatch(store, line_tokens):
    verb = line_tokens[0]
    args = line_tokens[1:]
    if verb == "STUDY":
        return mutations.cmd_study(store, args)
    if verb == "LESION":
        return mutations.cmd_lesion(store, args)
    if verb == "MEASURE":
        return mutations.cmd_measure(store, args)
    if verb == "UPDATE":
        return mutations.cmd_update(store, args)
    if verb == "DELETE":
        return mutations.cmd_delete(store, args)
    if verb == "UNDO":
        return history.cmd_undo(store, args)
    if verb == "QUERY":
        return query.cmd_query(store, args)
    if verb == "RANK":
        return ranking.cmd_rank(store, args)
    if verb == "STATS":
        if args:
            return "ERR ARG"
        return analytics.cmd_stats(store)
    if verb == "REPORT":
        return analytics.cmd_report(store, args)
    if verb == "RESET":
        if args:
            return "ERR ARG"
        store.reset()
        return "RESET"
    return "ERR SYNTAX"


def run_batch(store, k, reader):
    """Apply k sub-commands atomically; returns the aggregate output lines."""
    outs = []
    mark_value = history.mark(store)
    failed = False
    applied = 0
    while applied < k:
        line = reader()
        if line is None:
            outs.append("ERR ARG")
            failed = True
            break
        toks = tokenize(line)
        if not toks:
            continue
        applied += 1
        result = dispatch(store, toks)
        outs.append(result)
        if result.startswith("ERR"):
            failed = True
    if failed:
        history.rollback_to(store, mark_value)
        outs.append("BATCH ROLLBACK")
    return "\n".join(outs)


def main():
    store = Store()
    quiet = False
    while True:
        line = sys.stdin.readline()
        if line == "":
            break
        toks = tokenize(line)
        if not toks:
            continue
        verb = toks[0]
        if verb == "QUIT":
            break
        if verb == "BATCH":
            if len(toks) != 2:
                print("ERR ARG")
                continue
            k = parse_int(toks[1])
            if k is None or k < 1 or k > MAX_BATCH:
                print("ERR OVERFLOW")
                continue
            text = run_batch(store, k, sys.stdin.readline)
            if text != "":
                print(text)
            continue
        print(dispatch(store, toks))
    if quiet:
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
