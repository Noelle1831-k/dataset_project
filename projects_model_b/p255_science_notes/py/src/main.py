"""Table router and stdin-to-stdout protocol loop."""
import sys

from domain import DomainFault
from lexer import InputFault, tokenize
from metrics import query_stats
from ops import OperationEngine
from search import query_filter, query_top


def route_query(engine, args):
    """Select one of the three read-only query modes."""
    mode = args.get("mode", "filter")
    if mode == "filter":
        return query_filter(engine.repo, args)
    if mode == "top":
        return query_top(engine.repo, args)
    if mode == "stats":
        return query_stats(engine.repo, args)
    raise InputFault("BAD_ARG")


def dispatch(engine, command, args):
    """Dispatch a parsed command; return (lines, stop)."""
    if command in ("EXIT", "QUIT", "EOF"):
        return [], True
    if command == "CREATE":
        return engine.create(args), False
    if command == "NOTE":
        return engine.note(args), False
    if command == "UPDATE":
        return engine.update(args), False
    if command == "REMOVE":
        return engine.remove(args), False
    if command == "ROLLBACK":
        return engine.rollback(args), False
    if command == "QUERY":
        return route_query(engine, args), False
    raise InputFault("SYNTAX")


def run(stream, sink):
    """Consume protocol lines until a stop word or EOF."""
    engine = OperationEngine()
    for raw in stream:
        line = raw.strip()
        if not line:
            continue
        try:
            command, args = tokenize(line)
            lines, stop = dispatch(engine, command, args)
            for item in lines:
                print(item, file=sink)
            if stop:
                break
        except (InputFault, DomainFault) as fault:
            print(f"ERR {fault.code}", file=sink)
        except Exception:
            print("ERR INTERNAL", file=sink)
    return 0


def main():
    """CLI entry point."""
    return run(sys.stdin, sys.stdout)


if __name__ == "__main__":
    raise SystemExit(main())
