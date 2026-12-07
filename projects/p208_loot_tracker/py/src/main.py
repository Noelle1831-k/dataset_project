"""stdin -> stdout dispatcher for the loot tracker protocol."""

import sys

from parser import parse_command
from store import Store
from history import History
from mutations import add_item, update_item, remove_item, tick
from query import run_list
from analytics import run_stats


def dispatch(store, journal, cmd, args):
    """Route one command; returns (output lines, should_exit)."""
    if cmd == "QUIT":
        return ([], True)
    if cmd == "ADD":
        err, out, entry = add_item(store, args)
        if err is not None:
            return (["ERR " + err], False)
        journal.push(entry)
        return (out, False)
    if cmd == "UPDATE":
        err, out, entry = update_item(store, args)
        if err is not None:
            return (["ERR " + err], False)
        journal.push(entry)
        return (out, False)
    if cmd == "REMOVE":
        err, out, entry = remove_item(store, args)
        if err is not None:
            return (["ERR " + err], False)
        journal.push(entry)
        return (out, False)
    if cmd == "TICK":
        err, out, entry = tick(store, args)
        if err is not None:
            return (["ERR " + err], False)
        journal.push(entry)
        return (out, False)
    if cmd == "UNDO":
        if len(args) != 0:
            return (["ERR ARG"], False)
        code, kind = journal.undo(store)
        if code is not None:
            return (["ERR " + code], False)
        return (["OK UNDO " + kind], False)
    if cmd == "LIST":
        err, out = run_list(store, args)
        if err is not None:
            return (["ERR " + err], False)
        return (out, False)
    if cmd == "STATS":
        if len(args) != 0:
            return (["ERR ARG"], False)
        return (run_stats(store), False)
    return (["ERR CMD"], False)


def run_stream(text):
    """Consume the whole protocol transcript and produce the reply lines."""
    store = Store()
    journal = History()
    out = []
    for raw in text.split("\n"):
        cmd, args = parse_command(raw)
        if len(cmd) == 0:
            continue
        lines, stop = dispatch(store, journal, cmd, args)
        for line in lines:
            out.append(line)
        if stop:
            break
    return out


def main():
    text = sys.stdin.read()
    out = run_stream(text)
    if len(out) > 0:
        print("\n".join(out))


if __name__ == "__main__":
    main()
