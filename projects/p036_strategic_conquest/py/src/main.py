"""Command router and stdin->stdout execution loop for Strategic Conquest."""

import sys

import analytics
import mutations
import query
import ranking
from parser import tokenize
from store import Game


def handle(game, tokens):
    cmd = tokens[0].upper()
    args = tokens[1:]
    if cmd == "INIT":
        return mutations.init(game, args)
    if cmd == "CLAIM":
        return mutations.claim(game, args)
    if cmd == "MOVE":
        return mutations.move(game, args)
    if cmd == "TICK":
        return mutations.tick(game, args)
    if cmd == "UNDO":
        return mutations.undo(game, args)
    if cmd == "QUERY":
        return query.query(game, args)
    if cmd == "RANK":
        return ranking.rank(game, args)
    if cmd == "STATS":
        return analytics.stats(game, args)
    return ["ERR SYNTAX"]


def run(text):
    game = Game()
    for line in text.splitlines():
        tokens = tokenize(line)
        if not tokens:
            continue
        if tokens[0].upper() == "QUIT":
            break
        for out in handle(game, tokens):
            print(out)


if __name__ == "__main__":
    run(sys.stdin.read())
