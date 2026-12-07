"""stdin-to-stdout table router joining every key-finder module."""

import sys

from lexer import (CliError, tokenize_line, require, decode_id, decode_mode,
                   decode_tonic, decode_notes, decode_int)
from ops import OperationEngine


def handle_register(engine, fields):
    require(fields, ("id", "notes"), ())
    return engine.register(decode_id(fields["id"]), decode_notes(fields["notes"]))


def handle_update(engine, fields):
    require(fields, ("id", "notes"), ())
    return engine.update(decode_id(fields["id"]), decode_notes(fields["notes"]))


def handle_remove(engine, fields):
    require(fields, ("id",), ())
    return engine.remove(decode_id(fields["id"]))


def handle_analyze(engine, fields):
    require(fields, ("id",), ())
    return engine.analyze(decode_id(fields["id"]))


def handle_filter(engine, fields):
    require(fields, (), ("mode", "key", "min_confidence"))
    mode = decode_mode(fields["mode"]) if "mode" in fields else None
    tonic = decode_tonic(fields["key"]) if "key" in fields else None
    threshold = decode_int(fields["min_confidence"], 0, 10000) if "min_confidence" in fields else 0
    return engine.filter_tracks(mode, tonic, threshold)


def handle_leaderboard(engine, fields):
    require(fields, ("n",), ("mode",))
    mode = decode_mode(fields["mode"]) if "mode" in fields else None
    return engine.leaderboard(decode_int(fields["n"], 1, 20), mode)


def handle_rollback(engine, fields):
    require(fields, ("steps",), ())
    return engine.rollback(decode_int(fields["steps"], 1, 10000))


def dispatch(engine, command, fields):
    """Route one command, returning output lines or None to stop."""
    if command in ("EXIT", "QUIT"):
        if fields:
            raise CliError("SYNTAX")
        return None
    routes = {
        "REGISTER": handle_register,
        "UPDATE": handle_update,
        "REMOVE": handle_remove,
        "ANALYZE": handle_analyze,
        "FILTER": handle_filter,
        "LEADERBOARD": handle_leaderboard,
        "ROLLBACK": handle_rollback,
    }
    handler = routes.get(command)
    if handler is None:
        raise CliError("SYNTAX")
    return handler(engine, fields)


def main():
    """Consume the protocol from stdin, always exiting with code zero."""
    engine = OperationEngine()
    for raw in sys.stdin:
        try:
            parsed = tokenize_line(raw)
            if parsed is None:
                continue
            lines = dispatch(engine, parsed[0], parsed[1])
            if lines is None:
                break
            for line in lines:
                print(line)
        except CliError as exc:
            print(exc.line())
        except Exception:
            print("ERR ARG")
    return 0


if __name__ == "__main__":
    sys.exit(main())
