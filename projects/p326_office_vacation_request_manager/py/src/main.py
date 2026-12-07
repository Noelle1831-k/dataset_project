"""Command router and the stdin -> stdout execution loop."""

import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

from parser import tokenize
from store import Store
import mutations
import history
import query
import ranking
import analytics


def dispatch(store, hist, tokens):
    """Map one tokenised line onto a handler; None means quit."""
    cmd = tokens[0]
    if cmd == "ADD":
        return mutations.cmd_add(store, hist, tokens)
    if cmd == "UPDATE":
        return mutations.cmd_update(store, hist, tokens)
    if cmd == "DEL":
        return mutations.cmd_del(store, hist, tokens)
    if cmd == "APPROVE":
        return mutations.cmd_approve(store, hist, tokens)
    if cmd == "REJECT":
        return mutations.cmd_reject(store, hist, tokens)
    if cmd == "SETLIMIT":
        return mutations.cmd_setlimit(store, hist, tokens)
    if cmd == "GET":
        return query.cmd_get(store, tokens)
    if cmd == "LIST":
        return query.cmd_list(store, tokens)
    if cmd == "STATUS":
        return query.cmd_status(store, tokens)
    if cmd == "BALANCE":
        return query.cmd_balance(store, tokens)
    if cmd == "TOP":
        return ranking.cmd_top(store, tokens)
    if cmd == "STATS":
        return analytics.cmd_stats(store, tokens)
    if cmd == "WINDOW":
        return analytics.cmd_window(store, tokens)
    if cmd == "HISTORY":
        return history.cmd_history(store, hist, tokens)
    if cmd == "UNDO":
        return history.apply_undo(store, hist)
    if cmd == "QUIT" or cmd == "EOF":
        return None
    return ["ERR CMD"]


def run_stream(text):
    """Consume the whole protocol stream and return collected reply lines."""
    store = Store()
    hist = history.History()
    out = []
    for raw in text.splitlines():
        line = raw.strip()
        if not line:
            continue
        tokens = tokenize(line)
        if not tokens:
            continue
        reply = dispatch(store, hist, tokens)
        if reply is None:
            break
        for row in reply:
            out.append(row)
    return out


def main():
    """Read stdin to EOF, execute, then flush every reply line."""
    data = sys.stdin.read()
    lines = run_stream(data)
    for line in lines:
        print(line)
    return 0


if __name__ == "__main__":
    sys.exit(main())
