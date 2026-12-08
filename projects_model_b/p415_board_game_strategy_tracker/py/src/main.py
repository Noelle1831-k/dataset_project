"""Table-driven stdin/stdout command loop."""
import sys
from lexer import LexError, tokenize
from ops import (OpError, handle_eval, handle_filter, handle_init, handle_move,
                 handle_report, handle_undo)


def dispatch(command, args, registry, log):
    if command == "INIT":
        return handle_init(registry, log, args)
    if command == "MOVE":
        return handle_move(registry, log, args)
    if command == "UNDO":
        return handle_undo(registry, log, args)
    if command == "EVAL":
        return handle_eval(registry, args)
    if command == "FILTER":
        return handle_filter(registry, args)
    if command == "REPORT":
        return handle_report(registry, args)
    raise OpError("CMD")


def run():
    from registry import Repository
    from journal import JournalLog
    registry = Repository()
    log = JournalLog()
    for raw in sys.stdin:
        stripped = raw.strip()
        if not stripped:
            continue
        tokens = tokenize(stripped)
        command, args = tokens[0], tokens[1:]
        if command in ("QUIT", "EXIT"):
            return
        try:
            lines = dispatch(command, args, registry, log)
        except (LexError, OpError) as error:
            lines = [f"ERR {error.code}"]
        for line in lines:
            print(line)


if __name__ == "__main__":
    run()
