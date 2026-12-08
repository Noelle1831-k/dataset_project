"""Trip planner stdin-to-stdout protocol loop."""
import sys
from lexer import split_line
from metrics import build_report
from ops import OperationEngine
from search import filter_routes, plan_trip


def dispatch(engine, command, args):
    """Route one decoded command to the appropriate subsystem."""
    if command == "REGISTER":
        return [engine.register(args)]
    if command == "UPDATE":
        return [engine.update(args)]
    if command == "REMOVE":
        return [engine.remove(args)]
    if command == "ROLLBACK":
        return [engine.rollback(args)]
    if command == "FILTER":
        return filter_routes(engine.registry, args)
    if command == "PLAN":
        return plan_trip(engine.registry, args)
    if command == "REPORT":
        if args:
            return ["ERR SYNTAX"]
        return [build_report(engine.registry)]
    return ["ERR COMMAND"]


def main():
    """Consume protocol lines until EOF or an explicit exit."""
    engine = OperationEngine()
    for raw in sys.stdin:
        tokens = split_line(raw)
        if not tokens:
            continue
        command = tokens[0].upper()
        if command in ("EXIT", "QUIT"):
            break
        for line in dispatch(engine, command, tokens[1:]):
            print(line)


if __name__ == "__main__":
    main()
