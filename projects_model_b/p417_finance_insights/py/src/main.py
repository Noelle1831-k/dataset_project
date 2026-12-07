"""Line-oriented CLI router and stdin/stdout loop."""
import sys
from lexer import tokenize, command_arity
from registry import Registry
from ops import OperationEngine


def dispatch(engine, command, args):
    """Map a verb to its stateful operation or return a protocol error."""
    if command == "ACCOUNT":
        return engine.account(args)
    if command == "RECORD":
        return engine.record(args)
    if command == "UPDATE":
        return engine.update(args)
    if command == "REMOVE":
        return engine.remove(args)
    if command == "ROLLBACK":
        return engine.rollback(args)
    if command == "FILTER":
        return engine.filter(args)
    if command == "REPORT":
        return engine.report(args)
    return ["ERR UNKNOWN"]


def run(stream):
    """Process lines until EOF or an explicit exit token."""
    registry = Registry()
    engine = OperationEngine(registry)
    for raw in stream:
        parsed = tokenize(raw)
        if parsed is None:
            continue
        command, args = parsed
        if command in ("EXIT", "QUIT"):
            if args:
                print("ERR SYNTAX")
            break
        for line in dispatch(engine, command, args):
            print(line)
    return 0


def main():
    """Entry point with a clean process status."""
    return run(sys.stdin)


if __name__ == "__main__":
    raise SystemExit(main())
