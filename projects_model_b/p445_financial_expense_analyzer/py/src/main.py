"""Command router and stdin-to-stdout loop for the expense analyzer."""

import sys

from lexer import decode_category, decode_id, decode_int, decode_positive, tokenize
from metrics import MetricsCalculator, render_top
from ops import OperationEngine


def _arity(tokens, exact):
    """Check a fixed token count and return a canonical syntax error."""
    if len(tokens) < exact:
        return "ERR SYNTAX"
    if len(tokens) > exact:
        return "ERR TOO_MANY"
    return None


def _decode_amount(token):
    """Decode an expense amount with amount-specific diagnostics."""
    return decode_positive(token, 1000000000, "ERR BAD_AMOUNT")


def handle_line(engine, line):
    """Process one line and return (rendered lines, should_stop)."""
    tokens = tokenize(line)
    if not tokens:
        return [], False
    command = tokens[0].text
    if command in ("EXIT", "QUIT"):
        if len(tokens) > 1:
            return ["ERR TOO_MANY"], False
        return ["BYE"], True
    if command == "BUDGET":
        error = _arity(tokens, 3)
        if error:
            return [error], False
        category, error = decode_category(tokens[1])
        if error:
            return [error], False
        limit_cents, error = decode_positive(tokens[2], 1000000000, "ERR BAD_LIMIT")
        if error:
            return [error], False
        lines, error = engine.set_budget(category, limit_cents)
        return lines if error is None else [error], False
    if command == "REGISTER":
        error = _arity(tokens, 5)
        if error:
            return [error], False
        ident, error = decode_id(tokens[1])
        if error:
            return [error], False
        category, error = decode_category(tokens[2])
        if error:
            return [error], False
        amount, error = _decode_amount(tokens[3])
        if error:
            return [error], False
        day, error = decode_int(tokens[4], 1, 366, "ERR BAD_DAY")
        if error:
            return [error], False
        lines, error = engine.register(ident, category, amount, day)
        return lines if error is None else [error], False
    if command == "UPDATE":
        error = _arity(tokens, 4)
        if error:
            return [error], False
        ident, error = decode_id(tokens[1])
        if error:
            return [error], False
        amount, error = _decode_amount(tokens[2])
        if error:
            return [error], False
        day, error = decode_int(tokens[3], 1, 366, "ERR BAD_DAY")
        if error:
            return [error], False
        lines, error = engine.update(ident, amount, day)
        return lines if error is None else [error], False
    if command == "REMOVE":
        error = _arity(tokens, 2)
        if error:
            return [error], False
        ident, error = decode_id(tokens[1])
        if error:
            return [error], False
        lines, error = engine.remove(ident)
        return lines if error is None else [error], False
    if command == "ROLLBACK":
        error = _arity(tokens, 2)
        if error:
            return [error], False
        steps, error = decode_positive(tokens[1], engine.journal.size(), "ERR BAD_STEPS")
        if error:
            return [error], False
        lines, error = engine.rollback(steps)
        return lines if error is None else [error], False
    if command == "REPORT":
        return _handle_report(engine, tokens)
    return ["ERR UNKNOWN_COMMAND"], False


def _handle_report(engine, tokens):
    """Route SUMMARY, CATEGORY and TOP report modes."""
    if len(tokens) < 2:
        return ["ERR SYNTAX"], False
    mode = tokens[1].text
    calculator = MetricsCalculator(engine.registry)
    if mode == "SUMMARY":
        if len(tokens) > 2:
            return ["ERR TOO_MANY"], False
        return calculator.summary(), False
    if mode == "CATEGORY":
        if len(tokens) < 3:
            return ["ERR SYNTAX"], False
        if len(tokens) > 3:
            return ["ERR TOO_MANY"], False
        category, error = decode_category(tokens[2])
        if error:
            return [error], False
        if category not in engine.registry.names():
            return ["ERR NOT_FOUND"], False
        return calculator.category(category), False
    if mode == "TOP":
        if len(tokens) < 3:
            return ["ERR SYNTAX"], False
        if len(tokens) > 3:
            return ["ERR TOO_MANY"], False
        limit, error = decode_positive(tokens[2], 1000000, "ERR BAD_K")
        if error:
            return [error], False
        if limit == 0:
            return ["ERR EMPTY"], False
        return render_top(engine.registry, limit), False
    return ["ERR BAD_MODE"], False


def main():
    """Read commands until EXIT, QUIT or EOF."""
    engine = OperationEngine()
    stopped = False
    for physical in sys.stdin:
        if stopped:
            break
        try:
            lines, stopped = handle_line(engine, physical)
        except Exception:
            lines = ["ERR SYNTAX"]
        for line in lines:
            print(line)


if __name__ == "__main__":
    main()
