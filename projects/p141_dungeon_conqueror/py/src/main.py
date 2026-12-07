"""stdin-to-stdout command router for the Dungeon Conqueror engine."""

import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

from parser import tokenize, parse_int, in_range
from store import Game, reset_game
from mutations import add_entity, move_hero, attack_monster
from history import run_undo
from query import run_query
from analytics import run_stats


def initialize(game, tokens):
    """Parse INIT and replace the current simulation atomically."""
    if len(tokens) != 5:
        return ["ERR BAD_ARGS"]
    values = []
    for text in tokens[1:]:
        number = parse_int(text)
        if number is None:
            return ["ERR BAD_INT"]
        values.append(number)
    width, height, hero_hp, hero_atk = values
    if not in_range(width, 1, 50) or not in_range(height, 1, 50):
        return ["ERR BAD_VALUE"]
    if not in_range(hero_hp, 1, 10000) or not in_range(hero_atk, 1, 1000):
        return ["ERR BAD_VALUE"]
    reset_game(game, width, height, hero_hp, hero_atk)
    return ["OK INIT %d %d %d %d" % (width, height, hero_hp, hero_atk)]


def dispatch(game, line):
    """Translate one non-empty command line into output lines."""
    tokens = tokenize(line)
    if not tokens:
        return []
    command = tokens[0]
    if command == "INIT":
        return initialize(game, tokens)
    if command == "ADD":
        return add_entity(game, tokens)
    if command == "MOVE":
        return move_hero(game, tokens)
    if command == "ATTACK":
        return attack_monster(game, tokens)
    if command == "UNDO":
        return run_undo(game, tokens)
    if command == "QUERY":
        return run_query(game, tokens)
    if command == "STATS":
        if len(tokens) != 1:
            return ["ERR BAD_ARGS"]
        return run_stats(game)
    return ["ERR UNKNOWN_CMD"]


def main():
    game = Game()
    for line in sys.stdin:
        tokens = tokenize(line)
        if tokens and tokens[0] == "QUIT":
            break
        for output_line in dispatch(game, line):
            print(output_line)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
