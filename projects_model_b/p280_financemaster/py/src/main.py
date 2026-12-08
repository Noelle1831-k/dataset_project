"""Table-driven command router and stdin -> stdout CLI loop."""

import sys

from domain import kind_of
from lexer import arg_int, arg_text, parse_args, parse_int, split_line
from metrics import (MetricsCalculator, fmt_act, fmt_err, fmt_init, fmt_query,
                     fmt_report, fmt_stats, fmt_step, fmt_undo)
from ops import OperationEngine
from search import run_query

SORT_MODES = ("id", "amount", "top")
STATUS_MODES = ("ok", "void", "all")


def optional_int(params, name, default):
    """Decode an optional integer parameter as `(value, error_code)`."""
    if name not in params:
        return default, ""
    value = parse_int(params.get(name))
    if value is None:
        return 0, "SYNTAX"
    return value, ""


def cmd_init(engine, params):
    """INIT branch: require the three mandatory money amounts."""
    values = []
    for name in ("cash", "revenue", "opex"):
        if name not in params:
            return [fmt_err("MISSING_ARG")], False
        value, ok = arg_int(params, name)
        if not ok:
            return [fmt_err("SYNTAX")], False
        values.append(value)
    code, payload = engine.init(values[0], values[1], values[2])
    if code:
        return [fmt_err(code)], False
    return [fmt_init(payload)], False


def cmd_act(engine, params):
    """ACT branch: validate kind/amount then delegate policy checks."""
    if "kind" not in params or "amount" not in params:
        return [fmt_err("MISSING_ARG")], False
    amount, ok = arg_int(params, "amount")
    if not ok:
        return [fmt_err("SYNTAX")], False
    code, payload = engine.act(arg_text(params, "kind"), amount)
    if code:
        return [fmt_err(code)], False
    return [fmt_act(payload)], False


def cmd_step(engine, params):
    """STEP branch: optional turn count."""
    count, error = optional_int(params, "n", 1)
    if error:
        return [fmt_err(error)], False
    code, payload = engine.step(count)
    if code:
        return [fmt_err(code)], False
    return [fmt_step(payload)], False


def cmd_undo(engine, params):
    """UNDO branch: optional rollback depth."""
    count, error = optional_int(params, "n", 1)
    if error:
        return [fmt_err(error)], False
    code, payload = engine.undo(count)
    if code:
        return [fmt_err(code)], False
    return [fmt_undo(payload)], False


def cmd_query(engine, params):
    """QUERY branch: predicate, ordering and top-K pagination."""
    kind = arg_text(params, "kind").upper()
    if kind and kind_of(kind) is None:
        return [fmt_err("UNKNOWN_KIND")], False
    low, error = optional_int(params, "min", None)
    if error:
        return [fmt_err(error)], False
    high, error = optional_int(params, "max", None)
    if error:
        return [fmt_err(error)], False
    limit, error = optional_int(params, "limit", 0)
    if error:
        return [fmt_err(error)], False
    if limit < 0 or limit > 1000:
        return [fmt_err("RANGE")], False
    mode = arg_text(params, "sort") or "id"
    if mode not in SORT_MODES:
        return [fmt_err("SYNTAX")], False
    status = arg_text(params, "status") or "all"
    if status not in STATUS_MODES:
        return [fmt_err("SYNTAX")], False
    rows, count = run_query(engine.registry.items, kind or None, low, high,
                            status, mode, limit)
    return fmt_query(rows, count), False


def cmd_stats(engine, params):
    """STATS branch: integer rollup over live entries."""
    packet = MetricsCalculator(engine.registry).snapshot()
    return [fmt_stats(packet)], False


def cmd_report(engine, params):
    """REPORT branch: verdict, state snapshot and alert footer."""
    code, payload = engine.report()
    if code:
        return [fmt_err(code)], False
    return fmt_report(payload), False


def handle(engine, tokens):
    """Route one tokenised line to its command branch."""
    command, params = parse_args(tokens)
    if not command:
        return [fmt_err("SYNTAX")], False
    if command in ("EXIT", "QUIT"):
        return [], True
    if command == "INIT":
        return cmd_init(engine, params)
    if not engine.ready():
        return [fmt_err("NOT_INIT")], False
    if command == "ACT":
        return cmd_act(engine, params)
    if command == "STEP":
        return cmd_step(engine, params)
    if command == "UNDO":
        return cmd_undo(engine, params)
    if command == "QUERY":
        return cmd_query(engine, params)
    if command == "STATS":
        return cmd_stats(engine, params)
    if command == "REPORT":
        return cmd_report(engine, params)
    return [fmt_err("UNKNOWN_CMD")], False


def main():
    """Read protocol lines until EOF or EXIT and write responses."""
    engine = OperationEngine()
    for line in sys.stdin:
        tokens = split_line(line)
        if not tokens:
            continue
        try:
            lines, stop = handle(engine, tokens)
        except Exception:
            lines, stop = [fmt_err("SYNTAX")], False
        if lines:
            sys.stdout.write("\n".join(lines) + "\n")
            sys.stdout.flush()
        if stop:
            break
    return 0


if __name__ == "__main__":
    sys.exit(main())
