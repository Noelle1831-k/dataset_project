"""Command router and stdin/stdout line-protocol loop."""

import sys

from lexer import LexError, split_line
from metrics import MetricsError, apply_inspect, apply_report
from ops import OpError, OperationEngine
from registry import Registry
from journal import JournalLog
from search import apply_filter, apply_rank

CODE_MAP = {
    "syntax": "SYNTAX",
    "bad": "BAD_ARG",
    "exists": "EXISTS",
    "not_found": "NOT_FOUND",
    "empty": "EMPTY",
}


class Application:
    """Wire the registry, journal and operation engine together."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()
        self.engine = OperationEngine(self.registry, self.journal)

    def handle(self, line):
        """Return (lines, stop) for one protocol line."""
        tokens = split_line(line)
        if not tokens:
            return [], False
        command = tokens[0].upper()
        args = tokens[1:]
        try:
            if command in ("CREATE", "UPDATE", "REMOVE", "ROLLBACK"):
                return self.engine.dispatch(command, args), False
            if command == "FILTER":
                return apply_filter(self.registry, args), False
            if command == "RANK":
                return apply_rank(self.registry, args), False
            if command == "REPORT":
                if args:
                    return ["ERR SYNTAX"], False
                return apply_report(self.registry), False
            if command == "INSPECT":
                return apply_inspect(self.registry, args), False
            if command in ("EXIT", "QUIT"):
                return [], True
        except (OpError, MetricsError) as exc:
            return ["ERR " + CODE_MAP.get(exc.code, "UNKNOWN")], False
        except LexError as exc:
            code = "SYNTAX" if str(exc) == "syntax" else "BAD_ARG"
            return ["ERR " + code], False
        return ["ERR UNKNOWN"], False


def main():
    app = Application()
    for raw in sys.stdin:
        lines, stop = app.handle(raw)
        for line in lines:
            print(line)
        if stop:
            break
    return 0


if __name__ == "__main__":
    sys.exit(main())
