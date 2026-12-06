"""stdin -> stdout command router for the palette engine."""

import sys

import analytics
import mutations
import ranking
from parser import split_command
from store import new_store


def dispatch(store, verb, args):
    if verb == "IMG":
        return mutations.cmd_img(store, args)
    if verb == "SET":
        return mutations.cmd_set(store, args)
    if verb == "SHADE":
        return mutations.cmd_shade(store, args)
    if verb == "UNDO":
        return mutations.cmd_undo(store, args)
    if verb == "PALETTE":
        return ranking.cmd_palette(store, args, False)
    if verb == "COMP":
        return ranking.cmd_palette(store, args, True)
    if verb == "STATS":
        return analytics.cmd_stats(store, args)
    return ["ERR SYNTAX"]


def run(lines):
    store = new_store()
    for line in lines:
        verb, args = split_command(line)
        if verb is None:
            continue
        if verb == "QUIT" or verb == "EOF":
            break
        for text in dispatch(store, verb, args):
            print(text)


def main():
    run(sys.stdin.read().splitlines())


if __name__ == "__main__":
    main()
