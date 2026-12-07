"""ExpensePlanner stdin-to-stdout command router."""

import sys

import domain
import journal
import lexer
import metrics
import ops
import registry
import search


def _err(code, field=None):
    return "ERR {} {}".format(code, field) if field else "ERR {}".format(code)


def _handle_mutation(engine, tokens):
    command = tokens[0]
    if command == "BUDGET":
        if len(tokens) != 3:
            return _err("SYNTAX")
        period = tokens[1]
        if not lexer.valid_period(period):
            return _err("RANGE", "period")
        limit = lexer.parse_int(tokens[2])
        if limit is None:
            return _err("TYPE", "limit")
        if not lexer.in_range(limit, 0, lexer.MAX_CENTS):
            return _err("RANGE", "limit")
        return engine.set_budget(period, limit)
    if command == "ADD":
        if len(tokens) != 7:
            return _err("SYNTAX")
        ident = lexer.parse_int(tokens[1])
        if ident is None:
            return _err("TYPE", "id")
        if not lexer.in_range(ident, 1, lexer.MAX_ID):
            return _err("RANGE", "id")
        period = tokens[2]
        if not lexer.valid_period(period):
            return _err("RANGE", "period")
        category = lexer.normalize_category(tokens[3])
        if category is None:
            return _err("RANGE", "category")
        amount = lexer.parse_int(tokens[4])
        if amount is None:
            return _err("TYPE", "amount")
        if not lexer.in_range(amount, 0, lexer.MAX_CENTS):
            return _err("RANGE", "amount")
        day = lexer.parse_int(tokens[5])
        if day is None:
            return _err("TYPE", "day")
        if not lexer.in_range(day, 1, 31):
            return _err("RANGE", "day")
        essential = lexer.parse_int(tokens[6])
        if essential is None:
            return _err("TYPE", "essential")
        if essential not in (0, 1):
            return _err("RANGE", "essential")
        expense = domain.make_expense(ident, period, category, amount, day, essential)
        return engine.add(expense)
    if command == "UPDATE":
        if len(tokens) != 6:
            return _err("SYNTAX")
        ident = lexer.parse_int(tokens[1])
        if ident is None:
            return _err("TYPE", "id")
        if not lexer.in_range(ident, 1, lexer.MAX_ID):
            return _err("RANGE", "id")
        amount = lexer.parse_int(tokens[2])
        if amount is None:
            return _err("TYPE", "amount")
        if not lexer.in_range(amount, 0, lexer.MAX_CENTS):
            return _err("RANGE", "amount")
        day = lexer.parse_int(tokens[3])
        if day is None:
            return _err("TYPE", "day")
        if not lexer.in_range(day, 1, 31):
            return _err("RANGE", "day")
        category = lexer.normalize_category(tokens[4])
        if category is None:
            return _err("RANGE", "category")
        essential = lexer.parse_int(tokens[5])
        if essential is None:
            return _err("TYPE", "essential")
        if essential not in (0, 1):
            return _err("RANGE", "essential")
        return engine.update(ident, amount, day, category, essential)
    if command == "REMOVE":
        if len(tokens) != 2:
            return _err("SYNTAX")
        ident = lexer.parse_int(tokens[1])
        if ident is None:
            return _err("TYPE", "id")
        if not lexer.in_range(ident, 1, lexer.MAX_ID):
            return _err("RANGE", "id")
        return engine.remove(ident)
    return _err("SYNTAX")


def _handle_filter(repo, tokens):
    if len(tokens) < 2:
        return _err("SYNTAX").split()
    period = tokens[1]
    if not lexer.valid_period(period):
        return _err("RANGE", "period").split()
    options, bad = lexer.parse_filter_options(tokens[2:])
    if options is None:
        return [_err("SYNTAX" if bad == "SYNTAX" else "ARG", None if bad == "SYNTAX" else bad)]
    low = options.get("min")
    high = options.get("max")
    if low is not None and not lexer.in_range(low, 0, lexer.MAX_CENTS):
        return [_err("RANGE", "min")]
    if high is not None and not lexer.in_range(high, 0, lexer.MAX_CENTS):
        return [_err("RANGE", "max")]
    if low is not None and high is not None and low > high:
        return [_err("RANGE", "range")]
    cap = options.get("limit")
    if cap is not None and not lexer.in_range(cap, 1, lexer.MAX_FILTER_LIMIT):
        return [_err("RANGE", "limit")]
    return search.filter_expenses(repo, period, options)


def route(tokens, engine, repo, log):
    """Dispatch one already-tokenized line and return output lines."""
    command = tokens[0]
    if command in ("BUDGET", "ADD", "UPDATE", "REMOVE"):
        return [_handle_mutation(engine, tokens)]
    if command == "FILTER":
        return _handle_filter(repo, tokens)
    if command == "REPORT":
        if len(tokens) != 2:
            return [_err("SYNTAX")]
        if not lexer.valid_period(tokens[1]):
            return [_err("RANGE", "period")]
        return metrics.report_lines(repo, tokens[1])
    if command == "ROLLBACK":
        if len(tokens) != 2:
            return [_err("SYNTAX")]
        steps = lexer.parse_int(tokens[1])
        if steps is None:
            return [_err("TYPE", "steps")]
        if not lexer.in_range(steps, 1, lexer.MAX_STEPS):
            return [_err("RANGE", "steps")]
        return log.rollback(repo, steps)
    return [_err("SYNTAX")]


def run(stream):
    """Create a fresh engine and consume commands until EOF."""
    repo = registry.Repository()
    log = journal.JournalLog()
    engine = ops.OperationEngine(repo, log)
    for raw in stream:
        tokens = lexer.tokenize(raw)
        if not tokens:
            continue
        if tokens[0] in ("EXIT", "QUIT"):
            return 0
        for line in route(tokens, engine, repo, log):
            print(line)
    return 0


if __name__ == "__main__":
    sys.exit(run(sys.stdin))
