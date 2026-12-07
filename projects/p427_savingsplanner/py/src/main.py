"""Command router and stdin -> stdout execution loop."""

import sys

from parser import tokenize, parse_int, parse_positive, valid_id, valid_name
from store import Store, MONEY_LIMIT
from history import History
from mutations import open_account, deposit, withdraw, set_goal, undo
from query import query_accounts
from ranking import render_top
from analytics import report_lines, stats_lines


def dispatch(store, hist, cmd, args):
    """Route one parsed command to its handler."""
    if cmd == "OPEN":
        if len(args) != 3:
            return ["ERR SYNTAX"]
        acc_id, name, raw_target = args
        if not valid_id(acc_id) or not valid_name(name):
            return ["ERR ARGS"]
        ok, target = parse_int(raw_target)
        if not ok or target < 0 or target > MONEY_LIMIT:
            return ["ERR ARGS"]
        return open_account(store, hist, acc_id, name, target)
    if cmd == "DEPOSIT" or cmd == "WITHDRAW":
        if len(args) != 2:
            return ["ERR SYNTAX"]
        acc_id, raw_amount = args
        if not valid_id(acc_id):
            return ["ERR ARGS"]
        ok, amount = parse_positive(raw_amount)
        if not ok or amount > MONEY_LIMIT:
            return ["ERR ARGS"]
        if cmd == "DEPOSIT":
            return deposit(store, hist, acc_id, amount)
        return withdraw(store, hist, acc_id, amount)
    if cmd == "SETGOAL":
        if len(args) != 2:
            return ["ERR SYNTAX"]
        acc_id, raw_target = args
        if not valid_id(acc_id):
            return ["ERR ARGS"]
        ok, target = parse_int(raw_target)
        if not ok or target < 0 or target > MONEY_LIMIT:
            return ["ERR ARGS"]
        return set_goal(store, hist, acc_id, target)
    if cmd == "UNDO":
        if len(args) != 0:
            return ["ERR SYNTAX"]
        return undo(store, hist)
    if cmd == "TOP":
        if len(args) != 1:
            return ["ERR SYNTAX"]
        ok, k = parse_positive(args[0])
        if not ok:
            return ["ERR ARGS"]
        return render_top(store, k)
    if cmd == "QUERY":
        if len(args) != 1:
            return ["ERR SYNTAX"]
        prefix = args[0]
        if prefix != "-" and not valid_id(prefix):
            return ["ERR ARGS"]
        return query_accounts(store, prefix)
    if cmd == "REPORT":
        if len(args) != 0:
            return ["ERR SYNTAX"]
        return report_lines(store)
    if cmd == "STATS":
        if len(args) != 0:
            return ["ERR SYNTAX"]
        return stats_lines(store)
    return ["ERR SYNTAX"]


def run(lines):
    """Consume an iterable of input lines and emit output lines."""
    store = Store()
    hist = History()
    out = []
    for line in lines:
        tokens = tokenize(line)
        if len(tokens) == 0:
            continue
        cmd = tokens[0]
        if cmd == "QUIT":
            break
        if cmd == "EOF":
            break
        try:
            produced = dispatch(store, hist, cmd, tokens[1:])
        except Exception:
            produced = ["ERR SYNTAX"]
        for row in produced:
            out.append(row)
    return out


def main():
    """Entry point reading from standard input."""
    data = sys.stdin.read()
    lines = data.split("\n")
    for row in run(lines):
        print(row)
    return 0


if __name__ == "__main__":
    sys.exit(main())
