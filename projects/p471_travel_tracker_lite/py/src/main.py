"""Stdin -> stdout command router for the travel tracker engine."""

import sys

from parser import split_head, parse_int
from store import make_store, count_of, MAX_TRIPS
from mutations import mut_add, mut_upd, mut_del
from history import hist_undo
from query import normalize_mode, render_list
from ranking import render_top, MAX_K
from analytics import build_stats


def ok_lines(verb, tid, store):
    """Standard acknowledgement block shared by the three mutations."""
    return [f"OK {verb} {tid}", f"COUNT {count_of(store)}"]


def dispatch(store, verb, args):
    """Translate one parsed command into zero or more output lines."""
    if verb == "ADD":
        if len(args) != 7 and len(args) != 8:
            return ["ERR SYNTAX"]
        acts = "-" if len(args) == 7 else args[7]
        err = mut_add(store, args[0], args[1], args[2], args[3],
                      args[4], args[5], acts)
        if err is not None:
            return ["ERR " + err]
        return ok_lines("ADD", args[0], store)
    if verb == "UPD":
        if len(args) != 3:
            return ["ERR SYNTAX"]
        err = mut_upd(store, args[0], args[1], args[2])
        if err is not None:
            return ["ERR " + err]
        return ok_lines("UPD", args[0], store)
    if verb == "DEL":
        if len(args) != 1:
            return ["ERR SYNTAX"]
        err = mut_del(store, args[0])
        if err is not None:
            return ["ERR " + err]
        return ok_lines("DEL", args[0], store)
    if verb == "UNDO":
        if len(args) > 1:
            return ["ERR SYNTAX"]
        steps = 1
        if len(args) == 1:
            steps = parse_int(args[0])
            if steps is None:
                return ["ERR UNDO"]
        if steps < 1 or steps > MAX_TRIPS:
            return ["ERR UNDO"]
        err = hist_undo(store, steps)
        if err is not None:
            return ["ERR " + err]
        return [f"OK UNDO {steps}", f"COUNT {count_of(store)}"]
    if verb == "LIST":
        if len(args) != 1:
            return ["ERR SYNTAX"]
        mode = normalize_mode(args[0])
        if mode is None:
            return ["ERR MODE"]
        return render_list(store, mode)
    if verb == "TOP":
        if len(args) != 1:
            return ["ERR SYNTAX"]
        k = parse_int(args[0])
        if k is None or k < 1 or k > MAX_K:
            return ["ERR K"]
        return render_top(store, k)
    if verb == "STATS":
        if len(args) != 0:
            return ["ERR SYNTAX"]
        return build_stats(store)
    return ["ERR SYNTAX"]


def run_stream(stream, out):
    """Drive the engine until EOF or an explicit QUIT line."""
    store = make_store()
    for raw in stream:
        verb, args = split_head(raw)
        if verb is None:
            continue
        if verb == "QUIT":
            break
        for line in dispatch(store, verb, args):
            out.write(line + "\n")
    return 0


def main():
    run_stream(sys.stdin, sys.stdout)
    return 0


if __name__ == "__main__":
    sys.exit(main())
