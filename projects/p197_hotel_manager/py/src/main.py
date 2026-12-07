"""Command router and stdin -> stdout execution loop."""

import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

from store import Hotel
from history import History
import mutations
import query
import ranking
import analytics


def emit(lines):
    for line in lines:
        print(line)


def handle(hotel, history, tokens):
    command = tokens[0]
    if command == "INIT":
        return [mutations.do_init(hotel, history, tokens)]
    if command == "ADDROOM":
        return [mutations.do_addroom(hotel, history, tokens)]
    if command == "BOOK":
        return [mutations.do_book(hotel, history, tokens)]
    if command == "CHECKIN":
        return [mutations.do_checkin(hotel, history, tokens)]
    if command == "CHECKOUT":
        return [mutations.do_checkout(hotel, history, tokens)]
    if command == "PRICE":
        return [mutations.do_price(hotel, history, tokens)]
    if command == "STAFF":
        return [mutations.do_staff(hotel, history, tokens)]
    if command == "UNDO":
        if len(tokens) != 1:
            return ["ERR ARG"]
        label = history.undo(hotel)
        if label is None:
            return ["ERR UNDO"]
        return ["OK undo " + label]
    if command == "QUERY":
        return query.do_query(hotel, tokens)
    if command == "RANK":
        return ranking.do_rank(hotel, tokens)
    if command == "STATS":
        if len(tokens) != 1:
            return ["ERR ARG"]
        return analytics.do_stats(hotel)
    if command == "STATE":
        if len(tokens) != 1:
            return ["ERR ARG"]
        return analytics.do_state(hotel, history)
    if command == "HELP":
        return ["OK commands INIT ADDROOM BOOK CHECKIN CHECKOUT PRICE STAFF UNDO QUERY RANK STATS STATE"]
    return ["ERR CMD"]


def main():
    hotel = Hotel()
    history = History()
    for raw in sys.stdin:
        line = raw.strip()
        if line == "":
            continue
        tokens = line.split()
        if tokens[0] == "QUIT":
            break
        out = handle(hotel, history, tokens)
        for text in out:
            print(text)
    return 0


if __name__ == "__main__":
    sys.exit(main())
