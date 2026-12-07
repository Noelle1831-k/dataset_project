"""Table-driven stdin/stdout router for the calculator engine."""
import sys

from journal import JournalError, JournalLog
from lexer import LexError, is_identifier, parse_int, split_line
from metrics import MetricsError, build_report, render_report
from ops import EvalError, build_calculation, evaluate
from registry import Registry
from search import (SearchError, filter_calculations, format_ids,
                    format_ranked, leaderboard, parse_filters)


class CommandError(Exception):
    """CLI argument validation failure."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def require_identifier(text):
    if not is_identifier(text):
        raise CommandError("ARG")
    return text


def handle_set(registry, journal, parts):
    if len(parts) != 3:
        raise CommandError("ARG")
    name = require_identifier(parts[1])
    try:
        value = parse_int(parts[2])
    except LexError:
        raise CommandError("ARG")
    journal.capture(registry)
    registry.set_variable(name, value)
    return [f"OK SET name={name} value={value} rev={registry.revision}"]


def handle_eval(registry, journal, parts):
    if len(parts) < 3:
        raise CommandError("ARG")
    calc_id = require_identifier(parts[1])
    if registry.get_calculation(calc_id) is not None:
        raise CommandError("DUP")
    try:
        expr, value = evaluate(registry, " ".join(parts[2:]))
    except LexError:
        raise CommandError("SYNTAX")
    journal.capture(registry)
    calc = build_calculation(calc_id, expr, value)
    registry.add_calculation(calc)
    return [f"OK EVAL id={calc_id} value={value} band={calc.band}"]


def handle_filter(registry, parts):
    criteria = parse_filters(parts[1:])
    selected = filter_calculations(registry.all_calculations(), criteria)
    return [f"OK FILTER count={len(selected)} ids={format_ids(selected)}"]


def handle_leaderboard(registry, parts):
    if len(parts) != 2:
        raise CommandError("ARG")
    try:
        limit = parse_int(parts[1])
    except LexError:
        raise CommandError("ARG")
    ranked = leaderboard(registry.all_calculations(), limit)
    return [f"OK LEADERBOARD k={limit} count={len(ranked)} items={format_ranked(ranked)}"]


def handle_rollback(registry, journal, parts):
    if len(parts) != 2:
        raise CommandError("ARG")
    try:
        steps = parse_int(parts[1])
    except LexError:
        raise CommandError("ARG")
    restored = journal.rollback(registry, steps)
    return [f"OK ROLLBACK restored={restored} rev={registry.revision}"]


def dispatch(registry, journal, line):
    parts = split_line(line)
    if not parts:
        return [], False
    command = parts[0].upper()
    if command in ("EXIT", "QUIT"):
        if len(parts) != 1:
            raise CommandError("ARG")
        return [], True
    if command == "SET":
        return handle_set(registry, journal, parts), False
    if command == "EVAL":
        return handle_eval(registry, journal, parts), False
    if command == "INSPECT":
        if len(parts) != 2:
            raise CommandError("ARG")
        calc = registry.get_calculation(require_identifier(parts[1]))
        if calc is None:
            raise CommandError("NOT_FOUND")
        return [f"OK INSPECT id={calc.calc_id} expr={calc.expr} value={calc.value} band={calc.band}"], False
    if command == "FILTER":
        return handle_filter(registry, parts), False
    if command == "LEADERBOARD":
        return handle_leaderboard(registry, parts), False
    if command == "ROLLBACK":
        return handle_rollback(registry, journal, parts), False
    if command == "REPORT":
        if len(parts) != 1:
            raise CommandError("ARG")
        return [render_report(build_report(registry.all_calculations()))], False
    raise CommandError("UNKNOWN")


def run():
    """Read commands until EOF/EXIT and print exactly one response each."""
    registry = Registry()
    journal = JournalLog()
    for raw in sys.stdin:
        if not raw.strip():
            continue
        try:
            lines, stop = dispatch(registry, journal, raw)
        except (CommandError, EvalError, JournalError, MetricsError, SearchError) as exc:
            lines, stop = [f"ERR {getattr(exc, 'code', 'ARG')}"], False
        for line in lines:
            print(line)
        if stop:
            break
    return 0


if __name__ == "__main__":
    sys.exit(run())
