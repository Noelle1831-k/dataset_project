"""Command table router and stdin-to-stdout engine loop."""
import sys

from lexer import CliError, tokenize
from ops import OperationEngine


def build_handlers(engine):
    """Bind domain verbs to their stateful operation methods."""
    return {
        "DEFINE": engine.define,
        "APPEND": engine.append,
        "FILTER": engine.filter,
        "FORMAT": engine.format,
        "ROLLBACK": engine.rollback,
        "REPORT": engine.report,
        "LEADERBOARD": engine.leaderboard,
    }


def run(stream):
    """Consume protocol lines until EOF or a parameter-free exit verb."""
    engine = OperationEngine()
    handlers = build_handlers(engine)
    for raw_line in stream:
        if not raw_line.strip():
            continue
        try:
            parsed = tokenize(raw_line)
            if parsed is None:
                continue
            command, params = parsed
            if command in ("EXIT", "QUIT"):
                if params:
                    raise CliError("SYNTAX")
                return 0
            handler = handlers.get(command)
            if handler is None:
                raise CliError("SYNTAX")
            for line in handler(params):
                print(line)
        except CliError as error:
            print("ERR {}".format(error.code))
    return 0


def main():
    """Process standard input and close with the protocol exit code."""
    return run(sys.stdin)


if __name__ == "__main__":
    sys.exit(main())
