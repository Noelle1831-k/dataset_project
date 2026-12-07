"""CLI command router and stdin-to-stdout protocol loop."""

import sys

from domain import UNSET_BUDGET
from journal import JournalLog
from lexer import (CommandError, decode_amount, decode_category, decode_id,
                   decode_scope, decode_steps, decode_top, expect_arity, parse_line)
from metrics import render_categories, render_filter, render_stats, render_top
from ops import OperationEngine
from registry import Registry
from search import filter_items, ranked_categories


def dispatch(command, args, engine, registry):
    """Execute one parsed command and return output lines or None to stop."""
    if command in ("EXIT", "QUIT"):
        expect_arity(args, 0)
        return None
    if command == "REGISTER":
        expect_arity(args, 3)
        expense_id = decode_id(args[0])
        category = decode_category(args[1])
        amount = decode_amount(args[2])
        return [engine.register(expense_id, category, amount)]
    if command == "UPDATE":
        expect_arity(args, 2, 3)
        expense_id = decode_id(args[0])
        amount = decode_amount(args[1])
        category = decode_category(args[2]) if len(args) == 3 else None
        return [engine.update(expense_id, amount, category)]
    if command == "REMOVE":
        expect_arity(args, 1)
        return [engine.remove(decode_id(args[0]))]
    if command == "BUDGET":
        expect_arity(args, 2)
        return [engine.budget(decode_category(args[0]), decode_amount(args[1]))]
    if command == "ROLLBACK":
        expect_arity(args, 1)
        return [engine.rollback(decode_steps(args[0]))]
    if command == "REPORT":
        return dispatch_report(args, registry)
    raise CommandError("SYNTAX")


def dispatch_report(args, registry):
    """Route the four report modes with strict mode arity."""
    if not args:
        raise CommandError("SYNTAX")
    mode = args[0].upper()
    if mode == "FILTER":
        if len(args) != 4:
            raise CommandError("SYNTAX")
        scope = decode_scope(args[1])
        minimum = decode_amount(args[2])
        maximum = decode_amount(args[3])
        if minimum > maximum:
            raise CommandError("ARG")
        selected = filter_items(registry.active_items(), scope, minimum, maximum)
        return render_filter(selected)
    if mode == "STATS":
        if len(args) != 2:
            raise CommandError("SYNTAX")
        scope = decode_scope(args[1])
        selected = [item for item in registry.active_items() if scope == "*" or item.category == scope]
        budget = UNSET_BUDGET if scope == "*" else registry.budget_for(scope)
        return [render_stats(scope, selected, budget)]
    if mode == "TOP":
        if len(args) != 2:
            raise CommandError("SYNTAX")
        limit = decode_top(args[1])
        return render_top(ranked_categories(registry.active_items(), limit))
    if mode == "CATEGORIES":
        if len(args) != 1:
            raise CommandError("SYNTAX")
        return render_categories(registry)
    raise CommandError("SYNTAX")


def run():
    """Consume protocol lines until EOF or an explicit exit command."""
    registry = Registry()
    engine = OperationEngine(registry, JournalLog())
    for raw in sys.stdin:
        if not raw.strip():
            continue
        try:
            command, args = parse_line(raw)
            lines = dispatch(command, args, engine, registry)
            if lines is None:
                break
            for line in lines:
                print(line)
        except CommandError as error:
            print(f"ERR {error.code}")
        except (ValueError, OverflowError):
            print("ERR ARG")


if __name__ == "__main__":
    run()
