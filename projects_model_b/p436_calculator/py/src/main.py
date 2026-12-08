"""Table-driven stdin->stdout CLI loop for the Calculator+ engine."""
from __future__ import annotations

import sys

import domain
import lexer
import search
from metrics import MetricsCalculator, render_inspect
from ops import OperationEngine


class CalculatorCLI:
    """Routes protocol lines to the operation, query and metrics layers."""

    def __init__(self):
        self.engine = OperationEngine()
        self.metrics = MetricsCalculator(self.engine.registry)
        self.handlers = {
            "REGISTER": self.engine.register,
            "UPDATE": self.engine.update,
            "REMOVE": self.engine.remove,
            "ROLLBACK": self.engine.rollback,
            "FILTER": self.handle_filter,
            "LEADERBOARD": self.handle_leaderboard,
            "REPORT": self.handle_report,
            "INSPECT": self.handle_inspect,
        }

    def handle_filter(self, tokens):
        """Validate and run one FILTER predicate query."""
        if len(tokens) != 5:
            return ["ERR SYNTAX"]
        kind, status, op = tokens[1], tokens[2], tokens[3]
        if not search.is_kind_token(kind):
            return ["ERR BAD_KIND"]
        if status != "ALL" and status not in domain.STATUSES:
            return ["ERR BAD_ARG"]
        if op not in search.COMPARATORS:
            return ["ERR BAD_OP"]
        ok, target = lexer.parse_int(tokens[4], domain.VALUE_LIMIT)
        if not ok:
            return ["ERR BAD_VALUE"]
        rows = search.filter_records(self.engine.registry, kind, status, op, target)
        return search.render_filter(rows)

    def handle_leaderboard(self, tokens):
        """Validate and render a top-K ranking block."""
        if len(tokens) != 3:
            return ["ERR SYNTAX"]
        if not search.is_kind_token(tokens[2]):
            return ["ERR BAD_KIND"]
        ok, limit = lexer.parse_uint(tokens[1], 100)
        if not ok:
            return ["ERR BAD_ARG"]
        rows = search.leaderboard(self.engine.registry, limit, tokens[2])
        return search.render_leaderboard(rows)

    def handle_report(self, tokens):
        """Render scope statistics with the registry inventory footer."""
        if len(tokens) > 2:
            return ["ERR SYNTAX"]
        kind = "ALL" if len(tokens) == 1 else tokens[1]
        if not search.is_kind_token(kind):
            return ["ERR BAD_KIND"]
        return self.metrics.report(kind)

    def handle_inspect(self, tokens):
        """Resolve one record id into an INSPECT line."""
        if len(tokens) != 2:
            return ["ERR SYNTAX"]
        ok, rid = lexer.parse_uint(tokens[1], 10 ** 9)
        if not ok:
            return ["ERR BAD_ARG"]
        return render_inspect(self.engine.registry.get(rid))


def run(stdin):
    """Consume protocol lines and return the emitted output lines."""
    cli = CalculatorCLI()
    output = []
    for raw in stdin:
        tokens = lexer.tokenize(raw)
        if tokens is None:
            continue
        if not tokens:
            output.append("ERR SYNTAX")
            continue
        word = tokens[0].upper()
        if word in ("EXIT", "QUIT"):
            break
        handler = cli.handlers.get(word)
        if handler is None:
            output.append("ERR UNKNOWN_CMD")
            continue
        output.extend(handler(tokens))
    return output


def main():
    """Entry point: run the engine to EOF and flush one trailing newline."""
    output = run(sys.stdin)
    if output:
        sys.stdout.write("\n".join(output) + "\n")
    return 0


if __name__ == "__main__":
    sys.exit(main())
