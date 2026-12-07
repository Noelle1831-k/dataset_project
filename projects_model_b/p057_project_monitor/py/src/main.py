"""Branching stdin-to-stdout command router for the project monitor."""

import sys

from journal import JournalLog
from lexer import CliError, decode_enum, decode_int, tokenize_line
from metrics import render_project, render_report
from ops import OperationEngine
from registry import Registry
from search import filter_projects, leaderboard, parse_filter, metric_value


class CommandRouter:
    """Dispatch protocol lines against one stateful engine."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()
        self.engine = OperationEngine(self.registry, self.journal)

    def dispatch(self, tokens):
        """Return output lines; an empty list means the loop continues."""
        command = tokens[0].upper()
        args = tokens[1:]
        if command in ("EXIT", "QUIT"):
            if args:
                raise CliError("SYNTAX")
            return ["__STOP__"]
        if command == "REGISTER":
            return self.engine.register(args)
        if command == "UPDATE":
            return self.engine.update(args)
        if command == "REMOVE":
            return self.engine.remove(args)
        if command == "ROLLBACK":
            return self.engine.rollback(args)
        if command == "FILTER":
            spec = parse_filter(args)
            selected = filter_projects(self.registry.all_projects(), spec)
            lines = ["OK FILTER count=%d" % len(selected)]
            lines.extend(render_project(item) for item in selected)
            return lines
        if command == "LEADERBOARD":
            if len(args) != 2:
                raise CliError("SYNTAX")
            metric = decode_enum(args[0], ("progress", "spend", "risk"))
            top = decode_int(args[1], 1, 100)
            ranked = leaderboard(self.registry.all_projects(), metric, top)
            lines = ["OK LEADERBOARD metric=%s count=%d" %
                     (metric, len(ranked))]
            for rank, item in enumerate(ranked, start=1):
                lines.append("RANK rank=%d id=%s value=%d" %
                             (rank, item.ident, metric_value(item, metric)))
            return lines
        if command == "REPORT":
            if args:
                raise CliError("SYNTAX")
            return [render_report(self.registry.all_projects())]
        raise CliError("UNKNOWN")


def run_session(text):
    """Process all input lines and return exact stdout plus exit status."""
    router = CommandRouter()
    output = []
    for raw_line in text.splitlines():
        tokens = tokenize_line(raw_line)
        if not tokens:
            continue
        try:
            lines = router.dispatch(tokens)
        except CliError as error:
            output.append("ERR %s" % error.code)
            continue
        if lines and lines[0] == "__STOP__":
            return output, 0
        output.extend(lines)
    return output, 0


def main():
    """Read standard input and emit one line per command result."""
    lines, status = run_session(sys.stdin.read())
    if lines:
        sys.stdout.write("\n".join(lines) + "\n")
    return status


if __name__ == "__main__":
    raise SystemExit(main())
