"""Stdin-to-stdout command router for the Sports Betting Analyzer."""
import sys
from lexer import TokenError, tokenize
from ops import OperationEngine


def dispatcher(engine):
    """Return the fixed verb table used by the streaming loop."""
    return {
        "REGISTER": engine.register, "UPDATE": engine.update,
        "REMOVE": engine.remove, "EVAL": engine.evaluate,
        "QUERY": engine.query, "ROLLBACK": engine.rollback,
    }


def run(stream):
    """Consume lines until EXIT, QUIT or EOF; protocol errors never abort."""
    engine = OperationEngine()
    handlers = dispatcher(engine)
    for raw in stream:
        line = raw.strip()
        if not line:
            continue
        try:
            parsed = tokenize(line)
            if parsed is None:
                continue
            command, tokens = parsed
            if command in ("EXIT", "QUIT"):
                if tokens:
                    raise TokenError("BAD_ARG")
                print("OK EXIT")
                break
            if command not in handlers:
                raise TokenError("SYNTAX")
            for output in handlers[command](tokens):
                print(output)
        except TokenError as error:
            print("ERR {}".format(error.code))
        except Exception:
            print("ERR BAD_ARG")
    return 0


def main():
    """CLI entry point."""
    return run(sys.stdin)


if __name__ == "__main__":
    sys.exit(main())
