"""stdin-to-stdout CLI loop and command router."""
import sys

from lexer import InputError, tokenize
from domain import DomainError
from ops import OperationEngine


def run_stream(stream):
    """Process commands until EOF or a successful exit command."""
    engine = OperationEngine()
    stop = False
    for raw_line in stream:
        try:
            parsed = tokenize(raw_line)
            if parsed is None:
                continue
            command, options = parsed
            lines, stop = engine.execute(command, options)
            for line in lines:
                print(line)
        except InputError as exc:
            print(f"ERR {exc.code}")
        except DomainError:
            print("ERR DOMAIN")
        except (ValueError, KeyError, IndexError):
            print("ERR INTERNAL")
        if stop:
            break
    return 0


def main():
    """Entry point for the line-protocol engine."""
    return run_stream(sys.stdin)


if __name__ == "__main__":
    raise SystemExit(main())
