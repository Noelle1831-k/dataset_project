"""stdin/stdout command loop and table-driven dispatch."""

import sys

import metrics
import search
from journal import Journal
from lexer import parse_int, parse_line, require_keys
from ops import OperationEngine
from registry import Registry


class Cli:
    """Owns the single registry and journal for one process."""
    def __init__(self):
        self.registry = Registry()
        self.journal = Journal()
        self.ops = OperationEngine(self.registry, self.journal)

    def _filter(self, args):
        rows, error = search.filter_shapes(self.registry.ordered(), args)
        if error is not None:
            return ["ERR " + error], False
        lines = ["FILTER count=%d" % len(rows)]
        for shape in rows:
            lines.append(metrics.format_match(shape))
        lines.append("END count=%d" % len(rows))
        return lines, False

    def _report(self, args):
        bad_key = require_keys(args, {"top"}, set())
        if bad_key is not None:
            return ["ERR " + bad_key], False
        top = None
        if "top" in args:
            top = parse_int(args["top"], 1, 10)
            if top is None:
                return ["ERR ARG"], False
        summary = metrics.summarize(self.registry.ordered())
        lines = [metrics.format_report(summary, self.journal.version)]
        if top is not None:
            rows = search.leaderboard(self.registry.ordered(), top)
            for rank, shape in enumerate(rows, 1):
                lines.append(metrics.format_top(rank, shape))
        return lines, False

    def dispatch(self, command, args):
        """Route one validated token map to an operation."""
        if command == "REGISTER":
            return self.ops.register(args), False
        if command == "TRANSFORM":
            return self.ops.transform(args), False
        if command == "REMOVE":
            return self.ops.remove(args), False
        if command == "ROLLBACK":
            return self.ops.rollback(args), False
        if command == "INSPECT":
            bad_key = require_keys(args, {"id"}, {"id"})
            if bad_key is not None:
                return ["ERR " + bad_key], False
            shape = self.registry.get(args["id"])
            if shape is None:
                return ["ERR NOT_FOUND"], False
            return [metrics.format_shape(shape)], False
        if command == "FILTER":
            return self._filter(args)
        if command == "REPORT":
            return self._report(args)
        if command in ("EXIT", "QUIT"):
            bad_key = require_keys(args, set(), set())
            if bad_key is not None:
                return ["ERR " + bad_key], False
            return [], True
        return ["ERR CMD"], False


def run(lines):
    """Consume a stream of lines until EOF or a stop command."""
    cli = Cli()
    for raw in lines:
        command, args, error = parse_line(raw)
        if error is not None:
            print("ERR " + error)
            continue
        if command is None:
            continue
        output, stop = cli.dispatch(command, args)
        for line in output:
            print(line)
        if stop:
            break
    return 0


def main():
    """CLI entry point."""
    return run(sys.stdin)


if __name__ == "__main__":
    raise SystemExit(main())
