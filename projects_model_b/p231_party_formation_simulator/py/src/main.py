"""Command router and stdin-to-stdout execution loop."""

import sys

from domain import DomainError
from lexer import LexError, decode_int, parse_line
from metrics import render_rank
from ops import OperationEngine, check_keys
from search import rank_parties


EXIT_COMMANDS = {"EXIT", "QUIT"}


def dispatch(engine, command, args):
    """Execute one parsed command and return output lines."""
    table = {
        "REGISTER": engine.register,
        "FORM": engine.form,
        "UPDATE": engine.update,
        "REMOVE": engine.remove,
        "EVAL": engine.evaluate,
        "ROLLBACK": engine.rollback,
    }
    if command == "RANK":
        check_keys(args, {"top"}, {"top"})
        limit = decode_int(args["top"], 1, 1000)
        return render_rank(rank_parties(engine.parties, engine.registry, limit),
                           len(engine.parties))
    handler = table.get(command)
    if handler is None:
        raise DomainError("ERR UNKNOWN")
    return handler(args)


def run_stream(stream):
    """Process input lines until EOF or an explicit exit verb."""
    engine = OperationEngine()
    for line in stream:
        if not line.strip():
            continue
        try:
            parsed = parse_line(line)
            if parsed is None:
                continue
            command, args = parsed
            if command in EXIT_COMMANDS:
                break
            for output in dispatch(engine, command, args):
                print(output)
        except LexError as error:
            print(error.code)
        except (DomainError, ValueError) as error:
            code = getattr(error, "code", "ERR ARG")
            print(code)
    return 0


def main():
    """Console entry point."""
    return run_stream(sys.stdin)


if __name__ == "__main__":
    sys.exit(main())
