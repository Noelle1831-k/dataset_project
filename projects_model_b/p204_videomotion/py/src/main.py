"""Command router and the stdin -> stdout line-protocol loop."""
import sys

from journal import JournalLog
from lexer import ParseError, split_tokens
from ops import OperationEngine
from registry import Registry

STOP_WORDS = ("EXIT", "QUIT")


def run_line(engine, line):
    """Execute one raw line; return (output lines, should_stop)."""
    try:
        cmd, tokens = split_tokens(line)
        if cmd is None:
            return [], False
        if cmd in STOP_WORDS:
            return [], True
        return engine.dispatch(cmd, tokens), False
    except ParseError as err:
        detail = (" " + err.detail) if err.detail else ""
        return ["ERR %s%s" % (err.code, detail)], False


def build_engine():
    """Wire a fresh registry and journal into an operation engine."""
    return OperationEngine(Registry(), JournalLog())


def main(argv=None):
    """Consume stdin, emitting one deterministic record per accepted line."""
    engine = build_engine()
    output = []
    for line in sys.stdin:
        lines, stop = run_line(engine, line)
        output.extend(lines)
        if stop:
            break
    if output:
        sys.stdout.write("\n".join(output) + "\n")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
