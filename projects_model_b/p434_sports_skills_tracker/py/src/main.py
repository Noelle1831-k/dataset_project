"""Sports Skills Tracker stdin/stdout command router."""

import sys
from lexer import bounded_int, decode_command, split_kv, valid_atom
from ops import OperationEngine
from search import render_filtered, render_leaderboard


def route(engine, command, tokens):
    """Dispatch one parsed protocol command and return output lines."""
    if command == "REGISTER":
        return engine.register(tokens)
    if command == "LOG":
        return engine.log(tokens)
    if command == "UPDATE":
        return engine.update(tokens)
    if command == "REMOVE":
        return engine.remove(tokens)
    if command == "ROLLBACK":
        return engine.rollback(tokens)
    if command == "FILTER":
        kv = split_kv(tokens)
        if kv is None or not set(kv).issubset({"sport", "level", "min", "sort"}):
            return ["ERR SYNTAX"]
        sport = kv.get("sport")
        if sport is not None and not valid_atom(sport):
            return ["ERR ARG"]
        level = None if "level" not in kv else bounded_int(kv["level"], 1, 5)
        minimum = None if "min" not in kv else bounded_int(kv["min"], 0, 10000)
        if ("level" in kv and level is None) or ("min" in kv and minimum is None):
            return ["ERR ARG"]
        order = kv.get("sort", "mastery")
        if order not in ("mastery", "id", "reps"):
            return ["ERR ARG"]
        return render_filtered(engine.reg.all(), sport, level, minimum, order)
    if command == "LEADERBOARD":
        limit = 5
        if tokens:
            kv = split_kv(tokens)
            if kv is None or set(kv) != {"k"}:
                return ["ERR SYNTAX"]
            limit = bounded_int(kv["k"], 1, 100)
            if limit is None:
                return ["ERR ARG"]
        return render_leaderboard(engine.reg.all(), limit)
    return ["ERR COMMAND"]


def main():
    engine = OperationEngine()
    for raw in sys.stdin:
        line = raw.strip()
        if not line:
            continue
        command, tokens = decode_command(line)
        if command in ("EXIT", "QUIT"):
            break
        for output in route(engine, command, tokens):
            print(output)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
