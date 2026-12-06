"""Command router and stdin-to-stdout execution loop."""

import sys

from analytics import stats_report
from history import History
from mutations import (add_listing, buy_listing, delete_listing,
                       rate_player, update_listing)
from parser import bounded, tokenize
from query import search_listings
from ranking import rank_sellers
from store import Board


def dispatch(board, history, tokens):
    command = tokens[0]
    args = tokens[1:]
    if command == "INIT":
        if len(args) != 1:
            return "ERR ARG"
        gold = bounded(args[0], 0, 1000000000)
        if gold is None:
            return "ERR ARG"
        board.reset(gold)
        history.clear()
        return "OK INIT %d" % gold
    if command == "ADD":
        return add_listing(board, history, args)
    if command == "UPDATE":
        return update_listing(board, history, args)
    if command == "DEL":
        return delete_listing(board, history, args)
    if command == "BUY":
        return buy_listing(board, history, args)
    if command == "RATE":
        return rate_player(board, history, args)
    if command == "SEARCH":
        return search_listings(board, args)
    if command == "RANK":
        return rank_sellers(board, args)
    if command == "STATS":
        return stats_report(board, args)
    if command == "UNDO":
        return history.undo(board, args)
    return "ERR COMMAND"


def main():
    board = Board()
    history = History()
    for line in sys.stdin:
        tokens = tokenize(line)
        if len(tokens) == 0:
            continue
        if tokens[0] == "QUIT":
            break
        response = dispatch(board, history, tokens)
        print(response)
    return 0


if __name__ == "__main__":
    main()
