"""Command router and stdin/stdout execution loop."""

import sys

from parser import command_name, parse_int, tokenize
from store import Game
import history
import mutations
import query
import analytics


def dispatch(game, tokens):
    if not tokens:
        return True
    command = command_name(tokens[0])
    args = tokens[1:]
    if command == "ADD":
        print(mutations.add_pet(game, args))
    elif command == "TRAIN":
        print(mutations.train_pet(game, args))
    elif command == "CONTEST":
        print(mutations.run_contest(game, args))
    elif command == "TOURNAMENT":
        print(mutations.run_tournament(game, args))
    elif command == "QUERY":
        for line in query.run_query(game, args):
            print(line)
    elif command == "STATS":
        for line in analytics.run_stats(game, args):
            print(line)
    elif command == "UNDO":
        if len(args) > 1:
            print("ERR SYNTAX")
        else:
            steps = 1
            valid = True
            if len(args) == 1:
                parsed = parse_int(args[0], 1, 100)
                if parsed is None:
                    valid = False
                else:
                    steps = parsed
            if not valid:
                print("ERR ARG")
            elif history.can_undo(game, steps):
                history.undo(game, steps)
                print("OK UNDO %d" % steps)
            else:
                print("ERR NO_HISTORY")
    elif command == "QUIT":
        return False
    else:
        print("ERR SYNTAX")
    return True


def run_stream(stream):
    game = Game()
    for raw in stream:
        tokens = tokenize(raw)
        if not tokens:
            continue
        if not dispatch(game, tokens):
            break
    return 0


def main():
    return run_stream(sys.stdin)


if __name__ == "__main__":
    raise SystemExit(main())
