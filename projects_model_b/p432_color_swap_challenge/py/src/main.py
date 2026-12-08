"""Table-driven stdin/stdout command router for Color Swap Challenge."""

import sys

from journal import JournalLog
from lexer import command_arity, parse_line
from metrics import render_board, render_filter, render_init, render_stats, render_swap, render_undo
from ops import OperationEngine
from registry import Registry
from search import filter_positions, leaderboard


def emit_error(code):
    sys.stdout.write("ERR " + code + "\n")


def handle_command(parsed, registry, engine):
    """Dispatch one parsed command and return True when the loop should stop."""
    command = parsed["command"]
    args = parsed["args"]
    if command in ("QUIT", "EXIT"):
        return True
    if command == "INIT":
        ok, payload = engine.start(args)
        if not ok:
            emit_error(payload)
        else:
            print(render_init(payload))
        return False
    if command == "SWAP":
        ok, payload = engine.swap(args[0], args[1], args[2], args[3])
        if not ok:
            emit_error(payload)
        else:
            print(render_swap(payload))
        return False
    if command == "UNDO":
        ok, payload = engine.undo()
        if not ok:
            emit_error(payload)
        else:
            print(render_undo(payload))
        return False
    if command == "FILTER":
        ok, payload = engine.filter_color(args[0])
        if not ok:
            emit_error(payload)
        else:
            for line in render_filter(payload, filter_positions(registry.board, payload)):
                print(line)
        return False
    if command == "BOARD":
        if not registry.has_game():
            emit_error("NO_GAME")
        else:
            for line in render_board(registry):
                print(line)
        return False
    if command == "STATS":
        if not registry.has_game():
            emit_error("NO_GAME")
        else:
            print(render_stats(registry, leaderboard(registry.board)))
        return False
    emit_error("UNKNOWN_CMD")
    return False


def main():
    """Consume protocol lines until EOF or an explicit quit command."""
    registry = Registry()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    for raw in sys.stdin:
        parsed = parse_line(raw)
        if parsed["blank"]:
            continue
        if parsed["error"] is not None:
            emit_error(parsed["error"])
            continue
        expected = command_arity(parsed["command"])
        if expected >= 0 and len(parsed["args"]) != expected:
            emit_error("SYNTAX")
            continue
        if handle_command(parsed, registry, engine):
            break
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
