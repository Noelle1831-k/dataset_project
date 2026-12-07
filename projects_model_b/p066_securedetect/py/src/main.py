"""SecureDetect stdin/stdout command loop."""
import sys

from lexer import LexError, tokenize
from registry import Registry
from journal import JournalLog
from ops import dispatch


def run(stream):
    """Consume protocol lines, emitting stable records or ERR codes."""
    registry = Registry()
    journal = JournalLog()
    for raw_line in stream:
        try:
            parsed = tokenize(raw_line)
            if parsed is None:
                continue
            command, args = parsed
            if command in ("EXIT", "QUIT"):
                break
            for line in dispatch(registry, journal, command, args):
                sys.stdout.write(line + "\n")
        except LexError as error:
            sys.stdout.write("ERR {}\n".format(error.code))
        except Exception:
            sys.stdout.write("ERR SYNTAX\n")


def main():
    """Run the engine over standard input."""
    run(sys.stdin)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
