"""BookTrack CLI router and stdin-oriented line-protocol loop."""

import sys

from journal import JournalLog
from lexer import ProtocolError, parse_line
from ops import OperationEngine
from registry import Repository


def run(stream):
    """Process one command line at a time and keep every failure recoverable."""
    repository = Repository()
    engine = OperationEngine(repository, JournalLog())
    for raw in stream:
        try:
            parsed = parse_line(raw)
            if parsed is None:
                continue
            command, args = parsed
            if command in ("EXIT", "QUIT"):
                print("BYE")
                break
            print(engine.execute(command, args))
        except ProtocolError as exc:
            print(f"ERR {exc.code}")
        except (ValueError, KeyError):
            print("ERR RANGE")
        except Exception:
            print("ERR SYNTAX")


def main():
    """CLI entry point returning a successful process status."""
    run(sys.stdin)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
