"""Command router and stdin -> stdout execution loop."""

import sys

from parser import expect_tokens, is_identifier, is_name, parse_int, tokenize_line
from store import find_entity, new_world
from mutations import guard, spawn, special, strike
from history import undo
from query import run_query
from ranking import rank
from analytics import stats

SPECIAL_KINDS = ("flurry", "heavy", "sweep")


def read_range(text, low, high):
    value = parse_int(text)
    if value is None:
        return None, "ARG"
    if value < low or value > high:
        return None, "RANGE"
    return value, None


def handle_init(world, tokens):
    if not expect_tokens(tokens, 4, 4):
        return ["ERR SYNTAX"]
    level, err = read_range(tokens[1], 1, 5)
    if err is not None:
        return ["ERR " + err]
    max_hp, err = read_range(tokens[2], 50, 200)
    if err is not None:
        return ["ERR " + err]
    energy, err = read_range(tokens[3], 0, 120)
    if err is not None:
        return ["ERR " + err]
    world.reset(level, max_hp, energy)
    return ["OK %d %d %d" % (level, max_hp, energy)]


def handle_query(world, tokens):
    if not expect_tokens(tokens, 2, 3):
        return ["ERR SYNTAX"]
    mode = tokens[1].lower()
    arg = 0
    if mode == "all" or mode == "alive":
        if len(tokens) != 2:
            return ["ERR SYNTAX"]
    elif mode == "tier":
        if len(tokens) != 3:
            return ["ERR SYNTAX"]
        value, err = read_range(tokens[2], 1, 3)
        if err is not None:
            return ["ERR " + err]
        arg = value
    elif mode == "hp":
        if len(tokens) != 3:
            return ["ERR SYNTAX"]
        value, err = read_range(tokens[2], 0, 500)
        if err is not None:
            return ["ERR " + err]
        arg = value
    elif mode == "name":
        if len(tokens) != 3 or not is_identifier(tokens[2]):
            return ["ERR SYNTAX"]
        arg = tokens[2]
    else:
        return ["ERR SYNTAX"]
    return run_query(world, mode, arg)


def dispatch(world, tokens):
    cmd = tokens[0].upper()
    if cmd == "INIT":
        return handle_init(world, tokens)
    if not world.initialized:
        return ["ERR STATE"]
    if cmd == "SPAWN":
        if not expect_tokens(tokens, 6, 6):
            return ["ERR SYNTAX"]
        if not is_identifier(tokens[1]):
            return ["ERR ARG"]
        if not is_name(tokens[2]):
            return ["ERR ARG"]
        hp, err = read_range(tokens[3], 1, 500)
        if err is not None:
            return ["ERR " + err]
        atk, err = read_range(tokens[4], 1, 80)
        if err is not None:
            return ["ERR " + err]
        tier, err = read_range(tokens[5], 1, 3)
        if err is not None:
            return ["ERR " + err]
        code, line = spawn(world, tokens[1], tokens[2], hp, atk, tier)
        if code is not None:
            return ["ERR " + code]
        return [line]
    if cmd == "STRIKE":
        if not expect_tokens(tokens, 3, 3):
            return ["ERR SYNTAX"]
        combo, err = read_range(tokens[2], 1, 8)
        if err is not None:
            return ["ERR " + err]
        code, line = strike(world, tokens[1], combo)
        if code is not None:
            return ["ERR " + code]
        return [line]
    if cmd == "GUARD":
        if not expect_tokens(tokens, 3, 3):
            return ["ERR SYNTAX"]
        shield, err = read_range(tokens[2], 0, 40)
        if err is not None:
            return ["ERR " + err]
        code, line = guard(world, tokens[1], shield)
        if code is not None:
            return ["ERR " + code]
        return [line]
    if cmd == "SPECIAL":
        if not expect_tokens(tokens, 3, 3):
            return ["ERR SYNTAX"]
        kind = tokens[2].lower()
        if kind not in SPECIAL_KINDS:
            return ["ERR ARG"]
        code, line = special(world, tokens[1], kind)
        if code is not None:
            return ["ERR " + code]
        return [line]
    if cmd == "UNDO":
        if not expect_tokens(tokens, 2, 2):
            return ["ERR SYNTAX"]
        count, err = read_range(tokens[1], 1, 64)
        if err is not None:
            return ["ERR " + err]
        applied = undo(world, count)
        if applied == 0:
            return ["ERR NOUNDO"]
        return ["UNDO %d %d" % (applied, world.score)]
    if cmd == "QUERY":
        return handle_query(world, tokens)
    if cmd == "RANK":
        if not expect_tokens(tokens, 2, 2):
            return ["ERR SYNTAX"]
        k, err = read_range(tokens[1], 1, 48)
        if err is not None:
            return ["ERR " + err]
        return rank(world, k)
    if cmd == "STATS":
        if not expect_tokens(tokens, 1, 1):
            return ["ERR SYNTAX"]
        return stats(world)
    return ["ERR SYNTAX"]


def main():
    world = new_world()
    for raw in sys.stdin:
        tokens = tokenize_line(raw)
        if not tokens:
            continue
        if tokens[0].upper() == "QUIT":
            break
        for line in dispatch(world, tokens):
            print(line)
    return 0


if __name__ == "__main__":
    sys.exit(main())
