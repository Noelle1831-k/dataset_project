"""FamilyMusicJam stdin -> stdout command dispatcher."""

import sys

from analytics import do_stats
from history import History, do_undo
from mutations import do_add, do_del, do_set
from parser import tokenize
from query import do_list, do_mix, filter_tracks
from store import Store

COMMANDS = ("ADD", "SET", "DEL", "UNDO", "LIST", "MIX", "STATS")


def dispatch(store, hist, tokens):
    cmd = tokens[0].upper()
    if cmd == "ADD":
        return do_add(store, hist, tokens)
    if cmd == "SET":
        return do_set(store, hist, tokens)
    if cmd == "DEL":
        return do_del(store, hist, tokens)
    if cmd == "UNDO":
        return do_undo(store, hist, tokens)
    if cmd == "LIST":
        return do_list(store, tokens)
    if cmd == "MIX":
        if len(tokens) != 1:
            return ["ERR SYNTAX"]
        return do_mix(filter_tracks(store, None))
    if cmd == "STATS":
        return do_stats(store, tokens)
    return ["ERR SYNTAX"]


def run(stream):
    store = Store()
    hist = History()
    lines_out = []
    for raw in stream:
        line = raw.strip()
        if not line:
            continue
        tokens = tokenize(line)
        if len(tokens) == 0:
            continue
        head = tokens[0].upper()
        if head == "QUIT" or head == "EOF":
            break
        for out in dispatch(store, hist, tokens):
            lines_out.append(out)
    return lines_out


def main():
    for out in run(sys.stdin):
        print(out)


if __name__ == "__main__":
    main()
