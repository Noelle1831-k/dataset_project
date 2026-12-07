"""CLI entry point: stdin line loop, error boundary and stdout writer."""
import sys
from lexer import LexError, parse_line
from registry import Registry
from ops import OperationEngine
from journal import JournalLog


def create_engine():
    registry = Registry()
    journal = JournalLog()
    return OperationEngine(registry, journal), journal


def emit(lines):
    for line in lines:
        print(line)


def run():
    engine, _journal = create_engine()
    for raw in sys.stdin:
        try:
            request = parse_line(raw)
            if request is None:
                continue
            if request["cmd"] == "EXIT":
                break
            emit(engine.execute(request))
        except LexError as error:
            print("ERR " + error.code)
        except ValueError as error:
            print("ERR " + str(error))
        except Exception:
            print("ERR INTERNAL")
    return 0


if __name__ == "__main__":
    sys.exit(run())
