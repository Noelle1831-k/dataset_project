"""Command router and stdin-to-stdout loop for Jigsaw Mania."""
import sys

from journal import JournalLog
from lexer import ProtocolError, decode_filters, decode_id, decode_key_values
from lexer import decode_uint, fail, tokenize
from metrics import render_filter, render_leaderboard
from ops import OperationEngine
from registry import Registry
from search import filter_boards, leaderboard

UPDATE_KEYS = {"placed", "moves", "elapsed", "hints"}


def decode_updates(tokens):
    """Decode mutation key/value tokens into typed non-negative integers."""
    raw = decode_key_values(tokens, UPDATE_KEYS)
    return {key: decode_uint(value) for key, value in raw.items()}


def handle(verb, args, engine, registry):
    """Translate one decoded command into response lines."""
    if verb == "REGISTER":
        if len(args) != 3:
            fail("SYNTAX")
        return engine.register(decode_id(args[0]),
                               decode_uint(args[1], 1, 5),
                               decode_uint(args[2], 4, 1000))
    if verb == "UPDATE":
        if len(args) < 2:
            fail("SYNTAX")
        return engine.update(decode_id(args[0]), decode_updates(args[1:]))
    if verb == "REMOVE":
        if len(args) != 1:
            fail("SYNTAX")
        return engine.remove(decode_id(args[0]))
    if verb == "ROLLBACK":
        if len(args) != 1:
            fail("SYNTAX")
        return engine.rollback(decode_uint(args[0], 1, 1000000))
    if verb == "FILTER":
        return render_filter(filter_boards(registry, decode_filters(args)))
    if verb == "LEADERBOARD":
        if len(args) > 1:
            fail("SYNTAX")
        limit = 10
        if args:
            decoded = decode_key_values(args, {"top"})
            limit = decode_uint(decoded["top"], 1, 100)
        return render_leaderboard(leaderboard(registry, limit))
    fail("UNKNOWN")


def main():
    """Run the protocol until EOF or an explicit EXIT/QUIT command."""
    registry = Registry()
    engine = OperationEngine(registry, JournalLog())
    for raw_line in sys.stdin:
        if not raw_line.strip():
            continue
        try:
            verb, args = tokenize(raw_line)
            if verb in ("EXIT", "QUIT"):
                if args:
                    fail("SYNTAX")
                break
            for line in handle(verb, args, engine, registry):
                print(line)
        except ProtocolError as error:
            print("ERR %s" % error.code)
    return 0


if __name__ == "__main__":
    sys.exit(main())
