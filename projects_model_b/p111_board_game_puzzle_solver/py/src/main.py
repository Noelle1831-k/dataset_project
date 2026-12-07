"""stdin/stdout command router for the board puzzle solver."""
import sys
from lexer import InputError, parse_line, reject_args
from ops import OperationEngine


def dispatch(engine, parsed):
    """Route one parsed line, returning output lines or None to stop."""
    command = parsed.command
    args = parsed.args
    if command in ("QUIT", "EXIT"):
        reject_args(args)
        return None
    if command == "INIT":
        return engine.init(args)
    if command == "ADD":
        return engine.add(args)
    if command == "PLAY":
        return engine.play(args)
    if command == "UNDO":
        return engine.undo(args)
    if command == "EVAL":
        return engine.evaluate(args)
    if command == "QUERY":
        return engine.query(args)
    if command == "STATS":
        return engine.stats(args)
    raise InputError("UNKNOWN_CMD")


def run_cli(stream):
    """Consume input until EOF or a quit command and keep errors recoverable."""
    engine = OperationEngine()
    for raw in stream:
        try:
            parsed = parse_line(raw)
            if parsed is None:
                continue
            lines = dispatch(engine, parsed)
            if lines is None:
                break
            for line in lines:
                print(line)
        except InputError as error:
            print("ERR " + error.code)
        except (ValueError, TypeError):
            print("ERR SYNTAX")
    return 0


if __name__ == "__main__":
    raise SystemExit(run_cli(sys.stdin))
