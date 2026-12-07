"""stdin/stdout command dispatcher for Color Swap Challenge."""

import sys

import analytics
import history
import mutations
import parser as line_parser
import query
import store


def error(code):
    print("ERR " + code)


def cmd_init(game, args):
    if not line_parser.exactly(args, 6):
        error("BAD_ARGS")
        return
    values = line_parser.parse_many(args)
    if values is None:
        error("BAD_ARGS")
        return
    w, h, colors, seed, moves, target = values
    if not (3 <= w <= 10 and 3 <= h <= 10 and 3 <= colors <= 6):
        error("BAD_INIT")
        return
    if not (0 <= seed <= 999999 and 1 <= moves <= 100 and 1 <= target <= 1000):
        error("BAD_INIT")
        return
    game.reset(w, h, colors, seed, moves, target)
    print("OK INIT %d %d %d %d %d" % (w, h, colors, moves, target))


def cmd_swap(game, args):
    if not line_parser.exactly(args, 4):
        error("BAD_ARGS")
        return
    values = line_parser.parse_many(args)
    if values is None:
        error("BAD_ARGS")
        return
    code, info = mutations.attempt_swap(game, values[0], values[1], values[2], values[3])
    if code is not None:
        error(code)
        return
    removed, gained, chain, score, moves, status = info
    print("OK SWAP %d %d %d %d %d %s" % (
        removed, gained, chain, score, moves, analytics.status_name(status)))


def cmd_set(game, args):
    if not line_parser.exactly(args, 3):
        error("BAD_ARGS")
        return
    values = line_parser.parse_many(args)
    if values is None:
        error("BAD_ARGS")
        return
    code = mutations.paint_cell(game, values[0], values[1], values[2])
    if code is not None:
        error(code)
        return
    print("OK SET %d %d %d" % (values[0], values[1], values[2]))


def cmd_undo(game, args):
    if not line_parser.exactly(args, 0):
        error("BAD_ARGS")
        return
    code = history.undo(game)
    if code is not None:
        error(code)
        return
    print("OK UNDO %d %d %s" % (
        game.score, game.moves_left, analytics.status_name(game.status)))


def cmd_state(game, args):
    if not line_parser.exactly(args, 0):
        error("BAD_ARGS")
    elif not game.active:
        error("NOT_INITIALIZED")
    else:
        for line in analytics.state_lines(game):
            print(line)


def cmd_scan(game, args):
    if not line_parser.exactly(args, 0):
        error("BAD_ARGS")
    elif not game.active:
        error("NOT_INITIALIZED")
    else:
        print(analytics.scan_line(query.available_swaps(game)))


def cmd_stats(game, args):
    if not line_parser.exactly(args, 0):
        error("BAD_ARGS")
    elif not game.active:
        error("NOT_INITIALIZED")
    else:
        for line in analytics.stats_lines(game):
            print(line)


def run_line(game, line):
    parts = line_parser.tokenize(line)
    if not parts:
        return True
    command, args = line_parser.parse_command(parts)
    if command in ("QUIT", "EOF"):
        return False
    if command == "INIT":
        cmd_init(game, args)
    elif command == "SWAP":
        cmd_swap(game, args)
    elif command == "SET":
        cmd_set(game, args)
    elif command == "UNDO":
        cmd_undo(game, args)
    elif command == "STATE":
        cmd_state(game, args)
    elif command == "SCAN":
        cmd_scan(game, args)
    elif command == "STATS":
        cmd_stats(game, args)
    else:
        error("UNKNOWN_CMD")
    return True


def main():
    game = store.GameState()
    for line in sys.stdin:
        if not run_line(game, line):
            break
    return 0


if __name__ == "__main__":
    sys.exit(main())
