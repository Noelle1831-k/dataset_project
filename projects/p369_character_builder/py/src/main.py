"""Command router and stdin -> stdout execution loop for the builder CLI."""

import sys

from parser import split_line
from store import Store
from history import History
from mutations import cmd_init, cmd_create, cmd_set, cmd_equip, cmd_levelup, cmd_del
from query import cmd_get, cmd_list
from ranking import cmd_top
from analytics import cmd_stats

MUTATORS = {
    "CREATE": cmd_create,
    "SET": cmd_set,
    "EQUIP": cmd_equip,
    "LEVELUP": cmd_levelup,
    "DEL": cmd_del,
}


def dispatch(store, hist, tokens):
    """Route one tokenized line, returning the output lines and stop flag."""
    out = []
    if len(tokens) == 0:
        return (out, False)
    cmd = tokens[0].upper()
    args = tokens[1:]
    if cmd == "INIT":
        cmd_init(store, hist, args, out)
        return (out, False)
    if cmd == "QUIT":
        return (out, True)
    if cmd in MUTATORS:
        MUTATORS[cmd](store, hist, args, out)
        return (out, False)
    if cmd == "GET":
        cmd_get(store, args, out)
    elif cmd == "LIST":
        cmd_list(store, args, out)
    elif cmd == "TOP":
        cmd_top(store, args, out)
    elif cmd == "STATS":
        if len(args) != 0:
            out.append("ERR ARGS")
        else:
            cmd_stats(store, out)
    elif cmd == "UNDO":
        if len(args) != 0:
            out.append("ERR ARGS")
        else:
            op = hist.undo(store)
            if op is None:
                out.append("ERR EMPTY")
            else:
                out.append("OK UNDO " + op)
    else:
        out.append("ERR UNKNOWN")
    return (out, False)


def run(lines):
    """Execute a whole program text and return printable output lines."""
    store = Store()
    hist = History()
    emitted = []
    for raw in lines:
        tokens = split_line(raw)
        if len(tokens) == 0:
            continue
        out, stop = dispatch(store, hist, tokens)
        for line in out:
            emitted.append(line)
        if stop:
            break
    return emitted


def main():
    """Entry point reading all of stdin; blank lines are skipped."""
    text = sys.stdin.read()
    rows = []
    pending = []
    for ch in text:
        if ch == "\n":
            rows.append("".join(pending))
            pending = []
        else:
            pending.append(ch)
    if len(pending) > 0:
        rows.append("".join(pending))
    for line in run(rows):
        print(line)
    return 0


if __name__ == "__main__":
    sys.exit(main())
