"""Table-driven command router and stdin -> stdout engine loop."""

import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

from domain import OUTLIER_DELTA  # noqa: E402
from journal import Journal  # noqa: E402
from lexer import LexError, tokenize  # noqa: E402
from metrics import MetricsCalculator  # noqa: E402
from ops import OperationEngine  # noqa: E402
from registry import Registry  # noqa: E402
from search import FilterService, TopService  # noqa: E402


class Session:
    """Holds all long-lived services for one CLI run."""

    def __init__(self):
        self.registry = Registry()
        self.journal = Journal(self.registry)
        self.engine = OperationEngine(self.registry, self.journal)
        self.filters = FilterService(self.registry)
        self.tops = TopService(self.registry)
        self.metrics = MetricsCalculator(self.registry)

    def dispatch(self, tokens):
        """Route one tokenised command; returns (lines, stop_flag)."""
        verb = tokens[0].upper()
        args = tokens[1:]
        if verb in ("EXIT", "QUIT"):
            return [], True
        handler = HANDLERS.get(verb)
        if handler is None:
            raise LexError("UNKNOWN_CMD")
        return handler(self, args), False


HANDLERS = {
    "REGISTER": lambda session, args: session.engine.register(args),
    "UPDATE": lambda session, args: session.engine.update(args),
    "REMOVE": lambda session, args: session.engine.remove(args),
    "ROLLBACK": lambda session, args: session.engine.rollback(args),
    "FILTER": lambda session, args: session.filters.run(args),
    "TOP": lambda session, args: session.tops.run(args),
    "REPORT": lambda session, args: session.metrics.run(args),
}


def run_stream(stream, out):
    """Consume the line protocol until EOF or an EXIT/QUIT verb."""
    session = Session()
    for raw in stream:
        line = raw.rstrip("\r\n")
        try:
            tokens = tokenize(line)
            if not tokens:
                continue
            lines, stop = session.dispatch(tokens)
            for text in lines:
                out.write(text + "\n")
            if stop:
                break
        except LexError as err:
            out.write("ERR %s\n" % err.code)
        except Exception:
            out.write("ERR SYNTAX\n")


def main():
    """Process entry point."""
    run_stream(sys.stdin, sys.stdout)
    return 0


if __name__ == "__main__":
    sys.exit(main())
