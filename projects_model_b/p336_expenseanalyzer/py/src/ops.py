"""Stateful command operations and domain policy enforcement."""

import domain
import lexer
import metrics
import search


class OperationEngine:
    """Execute parsed commands against a registry, journal, and budget."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal
        self.budget = 0

    def _remember(self):
        self.journal.remember(self.registry.snapshot(), self.budget)

    def execute(self, command, args):
        try:
            return self._dispatch(command, args)
        except lexer.LexError as exc:
            return ["ERR " + exc.code]
        except ValueError:
            return ["ERR DOMAIN"]

    def _dispatch(self, command, args):
        if command == "REGISTER":
            return self._register(args)
        if command == "UPDATE":
            return self._update(args)
        if command == "REMOVE":
            return self._remove(args)
        if command == "INSPECT":
            return self._inspect(args)
        if command == "FILTER":
            return self._filter(args)
        if command == "LEADERBOARD":
            return self._leaderboard(args)
        if command == "REPORT":
            return self._report(args)
        if command == "BUDGET":
            return self._budget(args)
        if command == "ROLLBACK":
            return self._rollback(args)
        raise lexer.LexError("SYNTAX", "unknown command")

    def _register(self, args):
        lexer.require_arity(args, 4)
        record_id = lexer.parse_name(args[0], lexer.ID_MAX, "id")
        category = lexer.parse_name(args[1], lexer.CATEGORY_MAX, "category")
        amount = lexer.parse_int(args[2], 1, lexer.AMOUNT_MAX, "amount")
        flag = lexer.parse_int(args[3], 0, 1, "essential")
        if self.registry.contains(record_id):
            raise lexer.LexError("CONFLICT", "duplicate id")
        if self.registry.size() >= 2000:
            raise lexer.LexError("LIMIT", "capacity")
        self._remember()
        self.registry.add(domain.build_expense(record_id, category, amount, flag))
        return ["OK REGISTERED " + record_id]

    def _update(self, args):
        lexer.require_arity(args, 2)
        record_id = lexer.parse_name(args[0], lexer.ID_MAX, "id")
        amount = lexer.parse_int(args[1], 1, lexer.AMOUNT_MAX, "amount")
        old = self.registry.get(record_id)
        if old is None:
            raise lexer.LexError("NOT_FOUND", "id")
        self._remember()
        self.registry.put(domain.build_expense(record_id, old.category, amount, old.essential))
        return ["OK UPDATED " + record_id]

    def _remove(self, args):
        lexer.require_arity(args, 1)
        record_id = lexer.parse_name(args[0], lexer.ID_MAX, "id")
        if self.registry.get(record_id) is None:
            raise lexer.LexError("NOT_FOUND", "id")
        self._remember()
        self.registry.remove(record_id)
        return ["OK REMOVED " + record_id]

    def _inspect(self, args):
        lexer.require_arity(args, 1)
        record_id = lexer.parse_name(args[0], lexer.ID_MAX, "id")
        item = self.registry.get(record_id)
        if item is None:
            raise lexer.LexError("NOT_FOUND", "id")
        return metrics.render_record(item)

    def _filter(self, args):
        lexer.require_arity(args, 3)
        category = args[0]
        if category != "*":
            category = lexer.parse_name(category, lexer.CATEGORY_MAX, "category")
        low = lexer.parse_int(args[1], 0, lexer.BUDGET_MAX, "min")
        high = lexer.parse_int(args[2], 0, lexer.BUDGET_MAX, "max")
        if low > high:
            raise lexer.LexError("DOMAIN", "range")
        rows = search.filter_records(self.registry.records(), category, low, high)
        return metrics.render_filter(rows)

    def _leaderboard(self, args):
        lexer.require_arity(args, 1)
        limit = lexer.parse_int(args[0], 1, 100, "k")
        ranked = search.rank_categories(self.registry.category_totals(), limit)
        return metrics.render_leaderboard(ranked)

    def _report(self, args):
        lexer.require_arity(args, 0)
        summary = metrics.calculate(self.registry.records(), self.budget)
        return metrics.render_report(summary)

    def _budget(self, args):
        lexer.require_arity(args, 1)
        amount = lexer.parse_int(args[0], 0, lexer.BUDGET_MAX, "budget")
        self._remember()
        self.budget = amount
        return ["OK BUDGET " + str(amount)]

    def _rollback(self, args):
        lexer.require_arity(args, 1)
        steps = lexer.parse_int(args[0], 1, 100000, "steps")
        if self.journal.depth() == 0:
            raise lexer.LexError("EMPTY", "history")
        saved = self.journal.rollback(steps)
        if saved is None:
            raise lexer.LexError("ROLLBACK", "range")
        entries, budget = saved
        self.registry.restore(entries)
        self.budget = budget
        return ["OK ROLLBACK " + str(steps)]
