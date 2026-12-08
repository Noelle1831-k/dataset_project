"""Command router and stdin -> stdout loop for the stitcher engine."""

import sys

from domain import in_range
from journal import JournalLog
from lexer import parse_line, take_int
from metrics import report
from ops import dispatch
from registry import Registry
import search


class Engine:
    """Holds the registry and its journal and dispatches parsed commands."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog(self.registry)

    def execute(self, command, args):
        """Return `(lines, stop)` for one parsed command."""
        if command in ("EXIT", "QUIT"):
            return [], True
        if command == "ROLLBACK":
            return self._rollback(args), False
        if command == "FILTER":
            error, line = self._filter(args)
            if error:
                return ["ERR " + error], False
            return [line], False
        if command == "REPORT":
            error, lines = report(args, self.registry)
            if error:
                return ["ERR " + error], False
            return lines, False
        error, line = dispatch(command, args, self.registry)
        if error:
            return ["ERR " + error], False
        self.journal.record()
        return [line], False

    def _rollback(self, args):
        if "steps" not in args or any(key != "steps" for key in args):
            return ["ERR ARG"]
        error, steps = take_int(args, "steps", True, 1)
        if error:
            return ["ERR " + error]
        if steps < 1:
            return ["ERR ARG"]
        failure = self.journal.rollback(steps)
        if failure:
            return ["ERR " + failure]
        return [self.journal.describe(steps)]

    def _filter(self, args):
        allowed = ("field", "min", "max", "sort", "order", "limit")
        if any(key not in allowed for key in args):
            return "ARG", ""
        field = args.get("field", "exposure").lower()
        sort_field = args.get("sort", field).lower()
        if field not in search.FIELDS or sort_field not in search.FIELDS:
            return "ARG", ""
        low = -(1 << 62)
        high = 1 << 62
        if "min" in args:
            error, low = take_int(args, "min", False, 0)
            if error:
                return error, ""
        if "max" in args:
            error, high = take_int(args, "max", False, 0)
            if error:
                return error, ""
        if low > high:
            return "RANGE", ""
        order = args.get("order", "asc").lower()
        if order not in ("asc", "desc"):
            return "ARG", ""
        limit = 0
        if "limit" in args:
            error, limit = take_int(args, "limit", False, 0)
            if error:
                return error, ""
            if not in_range(limit, 0, 64):
                return "RANGE", ""
        picked = search.filter_frames(self.registry.frames_list(), field, low,
                                      high, sort_field, order == "desc", limit)
        ids = ",".join(frame.fid for frame in picked) if picked else "-"
        return None, "OK FILTER field=%s count=%d ids=%s" % (field, len(picked), ids)


def repl(engine, stream, out):
    """Read lines until EOF or an explicit exit command."""
    for raw in stream:
        line = raw.strip()
        if line == "":
            continue
        error, command, args = parse_line(line)
        if error:
            out.write("ERR " + error + "\n")
            continue
        lines, stop = engine.execute(command, args)
        for text in lines:
            out.write(text + "\n")
        if stop:
            break
    return 0


def main():
    """Entry point."""
    engine = Engine()
    repl(engine, sys.stdin, sys.stdout)
    return 0


if __name__ == "__main__":
    sys.exit(main())
