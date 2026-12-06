"""Stdin-to-stdout dispatcher for the Conquest Chronicles engine."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def run():
    empire = store.Store()
    for raw_line in sys.stdin:
        tokens = parser.split_tokens(raw_line)
        if not tokens:
            continue
        command = tokens[0].upper()
        if command == "INIT":
            if len(tokens) != 3:
                print("ERR SYNTAX")
                continue
            gold = parser.parse_nonneg(tokens[1])
            food = parser.parse_nonneg(tokens[2])
            if gold is None or food is None or gold > 1000000000 or food > 1000000000:
                print("ERR ARG")
                continue
            empire = store.Store(gold, food)
            print("OK INIT", gold, food, 0)
        elif command == "ADD":
            mutations.add(empire, tokens)
        elif command == "TRAIN":
            mutations.train(empire, tokens)
        elif command == "ATTACK":
            mutations.attack(empire, tokens)
        elif command == "RAZE":
            mutations.raze(empire, tokens)
        elif command == "UNDO":
            if len(tokens) != 2:
                print("ERR SYNTAX")
                continue
            steps = parser.parse_int(tokens[1])
            if steps is None or steps < 1 or steps > 1000000:
                print("ERR ARG")
                continue
            actual = history.undo(empire, steps)
            if actual == 0:
                print("ERR HISTORY")
            else:
                print("OK UNDO", actual, history.history_size(empire))
        elif command == "QUERY":
            query.query(empire, tokens)
        elif command == "RANK":
            ranking.rank(empire, tokens)
        elif command == "STATS":
            analytics.stats(empire, tokens)
        elif command == "QUIT":
            if len(tokens) != 1:
                print("ERR SYNTAX")
                continue
            break
        else:
            print("ERR COMMAND")


if __name__ == "__main__":
    run()
