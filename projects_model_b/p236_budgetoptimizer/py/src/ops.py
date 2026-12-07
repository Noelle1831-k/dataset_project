"""Stateful budget operations, policy rules and threshold triggers."""

import metrics
import search
from domain import Category, DAY_MAX, DAY_MIN, MAX_BUDGET, MAX_EXPENSE, MAX_INCOME
from journal import JournalLog
from lexer import LexError, parse_int, parse_name, split_options
from registry import Repository


class OperationEngine:
    """Holds all mutable budget state and executes domain commands."""

    def __init__(self):
        self.repo = Repository()
        self.journal = JournalLog()
        self.income = 0
        self.income_entries = 0

    def dispatch(self, verb, args):
        handler = HANDLERS.get(verb)
        if handler is None:
            return ["ERR SYNTAX"]
        try:
            return handler(self, args)
        except (LexError, KeyError) as exc:
            code = exc.code if isinstance(exc, LexError) else "UNKNOWN"
            return ["ERR " + code]


def op_category(engine, args):
    if len(args) != 2:
        raise LexError("SYNTAX")
    name = parse_name(args[0])
    budget = parse_int(args[1], 0, MAX_BUDGET)
    if name in engine.repo.data:
        raise LexError("DUP")
    engine.journal.record("CATEGORY", name, None, engine.income, engine.income_entries)
    engine.repo.add(Category(name, budget))
    return ["OK CATEGORY name=%s budget=%d" % (name, budget)]


def op_expense(engine, args):
    if len(args) != 3:
        raise LexError("SYNTAX")
    name = parse_name(args[0])
    amount = parse_int(args[1], 1, MAX_EXPENSE)
    day = parse_int(args[2], DAY_MIN, DAY_MAX)
    category = engine.repo.require(name)
    engine.journal.record("EXPENSE", name, category.snapshot(), engine.income, engine.income_entries)
    category.spent += amount
    category.count += 1
    return [
        "OK EXPENSE name=%s amount=%d day=%d spent=%d remaining=%d status=%s"
        % (name, amount, day, category.spent, category.remaining(), category.status())
    ]


def op_income(engine, args):
    if len(args) != 1:
        raise LexError("SYNTAX")
    amount = parse_int(args[0], 1, MAX_INCOME)
    engine.journal.record("INCOME", "", None, engine.income, engine.income_entries)
    engine.income += amount
    engine.income_entries += 1
    return ["OK INCOME total=%d entries=%d" % (engine.income, engine.income_entries)]


def op_update(engine, args):
    if len(args) != 2:
        raise LexError("SYNTAX")
    name = parse_name(args[0])
    budget = parse_int(args[1], 0, MAX_BUDGET)
    category = engine.repo.require(name)
    engine.journal.record("UPDATE", name, category.snapshot(), engine.income, engine.income_entries)
    category.budget = budget
    return [
        "OK UPDATE name=%s budget=%d spent=%d status=%s"
        % (name, budget, category.spent, category.status())
    ]


def op_remove(engine, args):
    if len(args) != 1:
        raise LexError("SYNTAX")
    name = parse_name(args[0])
    category = engine.repo.require(name)
    engine.journal.record("REMOVE", name, category.snapshot(), engine.income, engine.income_entries)
    engine.repo.drop(name)
    return ["OK REMOVE name=%s cats=%d" % (name, engine.repo.count())]


def op_filter(engine, args):
    return search.run_filter(engine.repo, args)


def op_leaderboard(engine, args):
    return search.run_leaderboard(engine.repo, args)


def op_report(engine, args):
    if args:
        raise LexError("ARG")
    return metrics.build_report(engine)


def op_rollback(engine, args):
    opts = split_options(args, {"steps"})
    if "steps" not in opts:
        raise LexError("ARG")
    steps = parse_int(opts["steps"], 1, 10000)
    if steps > engine.journal.size():
        raise LexError("RANGE")
    engine.income, engine.income_entries = engine.journal.rollback(steps, engine.repo)
    return [
        "OK ROLLBACK steps=%d cats=%d income=%d"
        % (steps, engine.repo.count(), engine.income)
    ]


HANDLERS = {
    "CATEGORY": op_category,
    "EXPENSE": op_expense,
    "INCOME": op_income,
    "UPDATE": op_update,
    "REMOVE": op_remove,
    "FILTER": op_filter,
    "LEADERBOARD": op_leaderboard,
    "REPORT": op_report,
    "ROLLBACK": op_rollback,
}
