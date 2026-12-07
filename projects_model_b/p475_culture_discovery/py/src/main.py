"""Command router and stdin-to-stdout event loop."""
import sys
from lexer import LexError, parse_line
from metrics import build_report, render_search
from ops import OperationEngine
import search


def dispatch(engine, command, fields):
    """Translate one decoded command into output lines and stop state."""
    if command == "REGISTER":
        ok, result = engine.register(fields)
        return [result if ok else "ERR " + result], False
    if command == "UPDATE":
        ok, result = engine.update(fields)
        return [result if ok else "ERR " + result], False
    if command == "REMOVE":
        ok, result = engine.remove(fields)
        return [result if ok else "ERR " + result], False
    if command == "ROLLBACK":
        ok, result = engine.rollback(fields)
        return [result if ok else "ERR " + result], False
    if command == "SEARCH":
        ok, matched, rows = search.search(engine.registry, fields)
        if not ok:
            return ["ERR BAD_ARG"], False
        return render_search(matched, rows), False
    if command == "REPORT":
        ok, lines = build_report(engine.registry, fields)
        return lines if ok else ["ERR BAD_ARG"], False
    if command in ("EXIT", "QUIT"):
        if fields:
            return ["ERR BAD_ARG"], False
        return [], True
    return ["ERR UNKNOWN"], False


def main():
    """Read records until EOF or an explicit EXIT token."""
    engine = OperationEngine()
    for raw in sys.stdin:
        line = raw.rstrip("\n")
        if not line.strip():
            continue
        try:
            command, fields = parse_line(line)
            lines, stop = dispatch(engine, command, fields)
        except LexError:
            lines, stop = ["ERR BAD_ARG"], False
        except (KeyError, ValueError, TypeError):
            lines, stop = ["ERR BAD_ARG"], False
        for output in lines:
            print(output)
        if stop:
            break
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
