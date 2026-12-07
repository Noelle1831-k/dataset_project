"""Command router and stdin -> stdout execution loop."""

import sys

from parser import tokenize, is_comment, parse_bound
from store import Store
from history import History
from mutations import cmd_set, cmd_del, cmd_calc, cmd_conv
from query import history_window, describe
from ranking import rank_lines
import analytics


def handle_hist(hist, args):
    if len(args) > 1:
        return ["ERR ARG HIST"]
    limit = hist.size()
    if len(args) == 1:
        ok, value = parse_bound(args[0], 0, 100000)
        if not ok:
            return ["ERR BADARG " + args[0]]
        limit = value
    entries = history_window(hist, limit)
    lines = ["OK HIST " + str(len(entries))]
    for line in describe(entries):
        lines.append(line)
    return lines


def handle_stats(store, args):
    if len(args) > 1:
        return ["ERR ARG STATS"]
    top = -1
    if len(args) == 1:
        ok, value = parse_bound(args[0], 0, 100)
        if not ok:
            return ["ERR BADARG " + args[0]]
        top = value
    stats = analytics.summary(store)
    lines = [analytics.format_stats(stats)]
    if top >= 0:
        for line in rank_lines(store.items(), top):
            lines.append(line)
    return lines


def dispatch(tokens, store, hist):
    cmd = tokens[0].upper()
    args = tokens[1:]
    if cmd == "SET":
        return cmd_set(store, hist, args)
    if cmd == "DEL":
        return cmd_del(store, hist, args)
    if cmd == "CALC":
        return cmd_calc(store, hist, args)
    if cmd == "CONV":
        return cmd_conv(store, hist, args)
    if cmd == "HIST":
        return handle_hist(hist, args)
    if cmd == "UNDO":
        if len(args) != 0:
            return ["ERR ARG UNDO"]
        ok, kind, name = hist.undo(store)
        if not ok:
            return ["ERR EMPTY"]
        return ["OK UNDO " + kind + " " + name]
    if cmd == "STATS":
        return handle_stats(store, args)
    return ["ERR CMD " + tokens[0]]


def run(stream):
    store = Store()
    hist = History()
    out = []
    for line in stream:
        tokens = tokenize(line)
        if is_comment(tokens):
            continue
        cmd = tokens[0].upper()
        if cmd == "EOF" or cmd == "QUIT":
            break
        out.extend(dispatch(tokens, store, hist))
    return out


def main():
    lines = run(sys.stdin.read().splitlines())
    if lines:
        sys.stdout.write("\n".join(lines) + "\n")
    return 0


if __name__ == "__main__":
    main()
