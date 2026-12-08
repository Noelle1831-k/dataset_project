"""Gunner Strike table router and stdin-to-stdout CLI loop."""
import sys

from lexer import decode_request
from metrics import build_report
from ops import OperationEngine
from search import run_query
from lexer import decode_int, validate_keys


def route(engine, command, pairs):
    """Dispatch one decoded request and return (lines, should_stop)."""
    if command in ("EXIT", "QUIT"):
        if pairs:
            return ["ERR SYNTAX"], False
        return ["BYE"], True
    if command == "INIT":
        ok, code, lines = engine.init(pairs)
    elif command == "MOVE":
        ok, code, lines = engine.move(pairs)
    elif command == "ENGAGE":
        ok, code, lines = engine.engage(pairs)
    elif command == "UPGRADE":
        ok, code, lines = engine.upgrade(pairs)
    elif command == "ROLLBACK":
        ok, code, lines = engine.rollback(pairs)
    elif command == "QUERY":
        ok, code, lines = run_query(engine.state, engine.registry, pairs, decode_int, validate_keys)
    elif command == "REPORT":
        if pairs:
            ok, code, lines = False, "SYNTAX", []
        else:
            ok, code, lines = build_report(engine.state, engine.registry, engine.journal)
    else:
        return ["ERR COMMAND"], False
    if not ok:
        return [f"ERR {code}"], False
    return lines, False


def main():
    """Read protocol lines until EXIT, QUIT or EOF."""
    engine = OperationEngine()
    for raw in sys.stdin:
        line = raw.rstrip("\n")
        if not line.strip() or line.lstrip().startswith("#"):
            continue
        request = decode_request(line)
        if request is None:
            continue
        command, pairs = request
        lines, stop = route(engine, command, pairs)
        for line in lines:
            print(line)
        if stop:
            break
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
