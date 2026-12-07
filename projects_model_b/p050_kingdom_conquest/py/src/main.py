"""Table-driven stdin/stdout router for the Kingdom Conquest engine."""

import sys

import metrics
import search
from journal import JournalLog
from lexer import ParseError, parse_line
from ops import OperationEngine
from registry import Repository


def _reject_args(args, command):
    if args:
        raise ParseError("ARG")


def dispatch(command, args, repo, engine):
    """Route a decoded command; returns (lines, stop_flag)."""
    if command in ("EXIT", "QUIT"):
        _reject_args(args, command)
        return [], True
    if command == "INIT":
        return engine.init(args), False
    if not repo.initialized():
        raise ParseError("STATE")
    if command == "DEVELOP":
        return engine.develop(args), False
    if command == "MARCH":
        return engine.march(args), False
    if command == "STEP":
        return engine.step(args), False
    if command == "UNDO":
        return engine.undo(args), False
    if command == "FILTER":
        return search.render_filter(repo.state, args), False
    if command == "REPORT":
        _reject_args(args, command)
        return metrics.render_report(repo.state), False
    raise ParseError("UNKNOWN")


def run(text):
    """Consume the whole stdin transcript and return the output lines."""
    repo = Repository()
    journal = JournalLog()
    engine = OperationEngine(repo, journal)
    output = []
    for line in text.splitlines():
        try:
            decoded = parse_line(line)
            if decoded is None:
                continue
            lines, stop = dispatch(decoded[0], decoded[1], repo, engine)
            output.extend(lines)
            if stop:
                break
        except ParseError as err:
            output.append("ERR %s" % err.code)
    return output


def main():
    """CLI entry point: stdin transcript to stdout lines, always exit 0."""
    sys.stdout.write("\n".join(run(sys.stdin.read())) + "\n")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
