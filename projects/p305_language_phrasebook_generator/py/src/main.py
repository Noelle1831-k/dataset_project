"""stdin -> stdout dispatcher for the phrasebook line protocol."""

import sys

from analytics import do_stats
from history import JOURNAL_LIMIT, Journal, undo
from mutations import do_add, do_del, do_quiz, do_upd
from parser import tokenize
from query import do_list
from ranking import do_plan, do_rank
from store import Store


def dispatch(store, journal, tokens):
    verb = tokens[0]
    args = tokens[1:]
    if verb == "ADD":
        return do_add(store, journal, args)
    if verb == "UPD":
        return do_upd(store, journal, args)
    if verb == "DEL":
        return do_del(store, journal, args)
    if verb == "QUIZ":
        return do_quiz(store, journal, args)
    if verb == "LIST":
        return do_list(store, args)
    if verb == "RANK":
        return do_rank(store, args)
    if verb == "PLAN":
        return do_plan(store, args)
    if verb == "STATS":
        return do_stats(store, args)
    if verb == "UNDO":
        if len(args) != 0:
            return ["ERR SYNTAX"]
        return undo(store, journal)
    return ["ERR CMD"]


def run(stream):
    store = Store()
    journal = Journal(JOURNAL_LIMIT)
    for raw in stream:
        tokens = tokenize(raw)
        if len(tokens) == 0:
            continue
        if tokens[0] == "QUIT":
            break
        for row in dispatch(store, journal, tokens):
            print(row)
    return 0


if __name__ == "__main__":
    sys.exit(run(sys.stdin))
