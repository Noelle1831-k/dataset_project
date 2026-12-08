"""Branch-table command router and stdin-to-stdout session loop."""
import sys

from lexer import LexError, decode_fields, split_line
from metrics import report
from ops import OpError, OperationEngine, require_track
from search import leaderboard, query


def dispatch(engine, command, args):
    """Run one decoded command and return output lines (or None to stop)."""
    if command == "EXIT":
        return None
    handlers = {
        "REGISTER": engine.register,
        "APPEND": engine.append,
        "UPDATE": engine.update,
        "REMOVE": engine.remove,
        "ROLLBACK": engine.rollback,
    }
    if command in handlers:
        return handlers[command](args)
    if command == "QUERY":
        return query(args, engine.registry.ordered())
    if command == "LEADERBOARD":
        return leaderboard(args, engine.registry.ordered())
    if command == "REPORT":
        ident = args.get("id")
        if ident is None:
            raise LexError("SYNTAX")
        return [report(require_track(engine.registry, ident))]
    raise LexError("CMD")


def handle_line(engine, line):
    """Parse and execute a line, converting all failures to one ERR line."""
    try:
        command, fields = split_line(line)
        args = decode_fields(fields)
        result = dispatch(engine, command, args)
    except LexError as error:
        return ["ERR " + str(error)]
    except OpError as error:
        return ["ERR " + str(error)]
    except (ValueError, IndexError, ZeroDivisionError):
        return ["ERR ARG"]
    return result


def main():
    engine = OperationEngine()
    for raw in sys.stdin:
        if not raw.strip():
            continue
        lines = handle_line(engine, raw)
        if lines is None:
            break
        for line in lines:
            print(line)


if __name__ == "__main__":
    main()
