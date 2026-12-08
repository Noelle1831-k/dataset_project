"""Command router and stdin/stdout loop for the advisory desk."""

import sys

from domain import MAX_BUDGET, MAX_ID, PRODUCTS, RISK_TIERS, score_of
from journal import JournalLog
from lexer import (
    LexError,
    check_ident,
    command_name,
    parse_fields,
    parse_int,
    require_fields,
    tokenize,
)
from metrics import render_client_line, render_report, render_stats, score_stats
from ops import OperationEngine
from registry import Registry
from search import filter_clients, top_clients

ALLOWED = {
    "REGISTER": {"client", "name", "budget", "risk"},
    "ADVISE": {"client", "product", "amount"},
    "REPORT": {"client"},
    "FILTER": {"risk", "min_budget", "max_budget", "product", "sort", "limit"},
    "LEADERBOARD": {"k"},
    "ROLLBACK": {"steps"},
    "EXIT": set(),
    "QUIT": set(),
}


class App:
    """Container wiring registry, journal and operation engine."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()
        self.engine = OperationEngine(self.registry, self.journal)


def handle_filter(app, fields):
    """Parse FILTER options and return result rows."""
    risk = None
    if "risk" in fields:
        risk = fields["risk"]
        if risk not in RISK_TIERS:
            raise LexError("ARG")
    product = None
    if "product" in fields:
        product = fields["product"]
        if product not in PRODUCTS:
            raise LexError("PRODUCT")
    low = parse_int(fields["min_budget"], 0, MAX_BUDGET) if "min_budget" in fields else None
    high = parse_int(fields["max_budget"], 0, MAX_BUDGET) if "max_budget" in fields else None
    if low is not None and high is not None and low > high:
        raise LexError("ARG")
    mode = fields.get("sort", "id")
    if mode not in ("id", "budget", "score"):
        raise LexError("ARG")
    limit = parse_int(fields["limit"], 1, 1000) if "limit" in fields else None
    rows = filter_clients(app.registry, risk, low, high, product, mode, limit)
    lines = []
    if not rows:
        lines.append("EMPTY")
    for client in rows:
        lines.append(render_client_line(client))
    lines.append("COUNT {0}".format(len(rows)))
    return lines


def handle_leaderboard(app, fields):
    """Rank top-K clients and append all-client score statistics."""
    k = parse_int(fields["k"], 1, 1000) if "k" in fields else 10
    rows = top_clients(app.registry, k)
    lines = []
    if not rows:
        lines.append("EMPTY")
    for rank, client in enumerate(rows, 1):
        lines.append("RANK {0} {1} {2}".format(rank, client.cid, score_of(client)))
    lines.append(render_stats(score_stats(app.registry.ordered())))
    lines.append("COUNT {0}".format(len(rows)))
    return lines


def handle_command(app, command, fields):
    """Dispatch one parsed command, returning (lines, stop)."""
    if command in ("EXIT", "QUIT"):
        if fields:
            raise LexError("SYNTAX")
        return ["BYE"], True
    if command == "REGISTER":
        require_fields(fields, ("client", "name", "budget", "risk"))
        code, produced = app.engine.register(fields)
        if code is not None:
            return ["ERR {0}".format(code)], False
        return produced, False
    if command == "ADVISE":
        require_fields(fields, ("client", "product", "amount"))
        code, produced = app.engine.advise(fields)
        if code is not None:
            return ["ERR {0}".format(code)], False
        return produced, False
    if command == "REPORT":
        require_fields(fields, ("client",))
        cid = check_ident(fields["client"], MAX_ID)
        client = app.registry.find(cid)
        if client is None:
            return ["ERR NOT_FOUND"], False
        return render_report(client), False
    if command == "FILTER":
        return handle_filter(app, fields), False
    if command == "LEADERBOARD":
        return handle_leaderboard(app, fields), False
    if command == "ROLLBACK":
        steps = parse_int(fields["steps"], 1, 1000) if "steps" in fields else 1
        if app.journal.is_empty():
            return ["ERR EMPTY"], False
        reverted = app.journal.rollback(app.registry, steps)
        remaining = app.journal.size()
        return ["OK ROLLBACK reverted={0} remaining={1}".format(reverted, remaining)], False
    raise LexError("SYNTAX")


def run():
    """Read stdin until EOF or an explicit exit command."""
    app = App()
    for raw in sys.stdin:
        if not raw.strip():
            continue
        try:
            tokens = tokenize(raw)
            command = command_name(tokens)
            if command not in ALLOWED:
                raise LexError("SYNTAX")
            fields = parse_fields(tokens[1:], ALLOWED[command])
            lines, stop = handle_command(app, command, fields)
        except LexError as exc:
            lines, stop = ["ERR {0}".format(exc.code)], False
        for line in lines:
            print(line)
        if stop:
            break
    return 0


if __name__ == "__main__":
    sys.exit(run())
