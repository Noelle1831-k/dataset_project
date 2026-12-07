"""Table-driven stdin-to-stdout command router."""
import sys

import journal
import lexer
import ops
import registry

COMMANDS = (
    "REGISTER", "UPDATE", "REMOVE", "ROLLBACK",
    "FILTER", "LEADERBOARD", "REPORT",
)


def dispatch(tokens, engine):
    """Route one tokenized line to a handler; return lines, error, stop."""
    command = tokens[0].upper()
    arguments = tokens[1:]
    if command in ("EXIT", "QUIT"):
        if arguments:
            return None, "BAD_SYNTAX", False
        return [], None, True
    if command == "REGISTER":
        lines, error = engine.register(arguments)
    elif command == "UPDATE":
        lines, error = engine.update(arguments)
    elif command == "REMOVE":
        lines, error = engine.remove(arguments)
    elif command == "ROLLBACK":
        lines, error = engine.rollback(arguments)
    elif command == "FILTER":
        lines, error = engine.filter(arguments)
    elif command == "LEADERBOARD":
        lines, error = engine.leaderboard(arguments)
    elif command == "REPORT":
        lines, error = engine.report(arguments)
    else:
        return None, "UNKNOWN_CMD", False
    return lines, error, False


def serve(stream):
    """Consume protocol lines until EOF or a valid EXIT/QUIT."""
    engine = ops.OperationEngine(registry.Registry(), journal.JournalLog())
    for line in stream:
        tokens = lexer.tokenize(line)
        if not tokens:
            continue
        lines, error, stop = dispatch(tokens, engine)
        if error is not None:
            print(f"ERR {error}")
        else:
            for output in lines:
                print(output)
        if stop:
            break
    return 0


def main():
    """CLI entry point."""
    return serve(sys.stdin)


if __name__ == "__main__":
    raise SystemExit(main())
