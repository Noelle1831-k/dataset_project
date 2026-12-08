"""Branching command router and stdin-to-stdout engine loop."""
import sys
from domain import QUALITIES
from journal import JournalLog
from lexer import InputError, expect_arity, parse_int, parse_loop_id, parse_quality, tokenize
from metrics import report_line
from ops import OperationEngine
from registry import Registry
from search import filter_events, leaderboard


def dispatch(tokens, registry, operations):
    """Route one token row and return (output lines, should_stop)."""
    if not tokens:
        return [], False
    command = tokens[0].upper()
    if command in ("EXIT", "QUIT"):
        expect_arity(tokens, 1)
        return [], True
    if command == "CREATE":
        expect_arity(tokens, 4)
        loop_id = parse_loop_id(tokens[1])
        tempo = parse_int(tokens[2], 20, 300)
        key = parse_int(tokens[3], 0, 11)
        return [operations.create(loop_id, tempo, key)], False
    if command == "SET":
        expect_arity(tokens, 6)
        loop_id = parse_loop_id(tokens[1])
        slot = parse_int(tokens[2], 0, 31)
        degree = parse_int(tokens[3], 0, 11)
        quality = parse_quality(tokens[4], QUALITIES)
        beats = parse_int(tokens[5], 1, 16)
        return [operations.set_chord(loop_id, slot, degree, quality, beats)], False
    if command == "REMOVE":
        expect_arity(tokens, 3)
        return [operations.remove_chord(parse_loop_id(tokens[1]), parse_int(tokens[2], 0, 31))], False
    if command == "ROLLBACK":
        expect_arity(tokens, 3)
        return [operations.rollback(parse_loop_id(tokens[1]), parse_int(tokens[2], 1, 64))], False
    if command == "FILTER":
        expect_arity(tokens, 4)
        quality = parse_quality(tokens[1], QUALITIES)
        low = parse_int(tokens[2], 0, 16)
        high = parse_int(tokens[3], 0, 16)
        if low > high:
            raise InputError("ERR ARG")
        return filter_events(registry, quality, low, high), False
    if command == "REPORT":
        expect_arity(tokens, 2)
        loop = registry.get(parse_loop_id(tokens[1]))
        if loop is None:
            raise InputError("ERR NOT_FOUND")
        if not loop["chords"]:
            raise InputError("ERR EMPTY")
        return [report_line(loop)], False
    if command == "LEADERBOARD":
        expect_arity(tokens, 2)
        return leaderboard(registry, parse_int(tokens[1], 1, 100)), False
    raise InputError("ERR SYNTAX")


def run():
    """Consume stdin, emit canonical rows, and recover from each bad line."""
    registry = Registry()
    operations = OperationEngine(registry, JournalLog())
    for raw in sys.stdin:
        tokens = tokenize(raw)
        if not tokens:
            continue
        try:
            lines, stop = dispatch(tokens, registry, operations)
        except InputError as error:
            print(error.code)
            continue
        for line in lines:
            print(line)
        if stop:
            break
    return 0


if __name__ == "__main__":
    raise SystemExit(run())
