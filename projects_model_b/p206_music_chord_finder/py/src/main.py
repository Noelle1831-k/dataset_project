"""Command router and stdin/stdout loop for the chord engine."""
import sys

from lexer import decode_line
from metrics import MetricsCalculator
from ops import OperationEngine
from search import filter_events


def route(engine, metrics, command, args):
    """Dispatch one parsed command to an operation or query service."""
    if command == "ADD":
        return engine.add(args)
    if command == "UPDATE":
        return engine.update(args)
    if command == "REMOVE":
        return engine.remove(args)
    if command == "INSPECT":
        return engine.inspect(args)
    if command == "FILTER":
        return filter_events(engine.registry.ordered(), args)
    if command == "REPORT":
        return ["ERR ARG"] if args else metrics.calculate(engine.registry.ordered())
    if command == "ROLLBACK":
        return engine.rollback(args)
    return ["ERR SYNTAX"]


def main():
    """Consume commands until EOF or a bare EXIT/QUIT."""
    engine = OperationEngine()
    metrics = MetricsCalculator()
    for raw in sys.stdin:
        decoded = decode_line(raw)
        if decoded["kind"] == "empty":
            continue
        if decoded["kind"] == "error":
            print(decoded["code"])
            continue
        command, args = decoded["command"], decoded["args"]
        if command in ("EXIT", "QUIT"):
            if args:
                print("ERR SYNTAX")
            else:
                break
            continue
        for line in route(engine, metrics, command, args):
            print(line)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
