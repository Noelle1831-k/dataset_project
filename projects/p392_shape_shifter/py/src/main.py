#!/usr/bin/env python3
import sys

from parser import (ParseError, tokenize, parse_init, parse_add,
                    parse_place, parse_rotate, parse_remove, parse_undo,
                    parse_empty)
from store import Game
from query import state_lines, target_total
from mutations import add_piece, place_piece, rotate_piece, remove_piece
from history import undo_count
from analytics import stats_lines


def execute(game, raw_line):
    tokens = tokenize(raw_line)
    if not tokens:
        return []
    command = tokens[0].upper()
    args = tokens[1:]
    try:
        if command == "QUIT":
            if args:
                return ["ERR SYNTAX"]
            return ["QUIT"]
        if command == "INIT":
            width, height, mask = parse_init(args)
            game.reset(width, height, mask)
            return ["OK INIT w=%d h=%d target=%d" % (
                width, height, target_total(game))]
        if not game.initialized:
            return ["ERR STATE"]
        if command == "ADD":
            pid, kind, size = parse_add(args)
            return [add_piece(game, pid, kind, size)]
        if command == "PLACE":
            pid, x, y = parse_place(args)
            return [place_piece(game, pid, x, y)]
        if command == "ROTATE":
            pid = parse_rotate(args)
            return [rotate_piece(game, pid)]
        if command == "REMOVE":
            pid = parse_remove(args)
            return [remove_piece(game, pid)]
        if command == "UNDO":
            count = parse_undo(args)
            return [undo_count(game, count)]
        if command == "STATE":
            parse_empty(args)
            return state_lines(game)
        if command == "STATS":
            parse_empty(args)
            return stats_lines(game)
        return ["ERR UNKNOWN"]
    except ParseError as error:
        return [error.code]


def main():
    game = Game()
    for raw_line in sys.stdin:
        output = execute(game, raw_line)
        for line in output:
            if line == "QUIT":
                return
            print(line)
    return


if __name__ == "__main__":
    main()
