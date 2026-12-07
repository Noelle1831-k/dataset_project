"""Stateful command operations and protocol policy."""

from lexer import (
    parse_uint, valid_id, valid_name, valid_category,
    MAX_MINUTE, MAX_ROLLBACK, MAX_LEADERBOARD,
)
from domain import new_task, valid_registration, MAX_TASKS
from search import filter_category, top_tasks
from metrics import report_line, summary_line, rank_line, leaderboard_header


class OperationEngine:
    """Applies validated commands against a registry plus its journal."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    @staticmethod
    def _error(code):
        return False, [f"ERR {code}"]

    def _record(self):
        self.journal.record(self.registry.snapshot())

    def register(self, args):
        if len(args) != 5:
            return self._error("SYNTAX")
        task_id, name, category, budget_text, alert_text = args
        if not valid_id(task_id) or not valid_name(name):
            return self._error("SYNTAX")
        if not valid_category(category):
            return self._error("SYNTAX")
        budget = parse_uint(budget_text, 1_000_000)
        alert_at = parse_uint(alert_text, 1_000_000)
        if budget is None or alert_at is None:
            return self._error("SYNTAX")
        if budget < 1 or alert_at > budget:
            return self._error("RANGE")
        if self.registry.has(task_id):
            return self._error("DUPLICATE")
        if self.registry.count() >= MAX_TASKS:
            return self._error("RANGE")
        self._record()
        self.registry.add(new_task(task_id, name, category, budget, alert_at))
        return True, [f"OK REGISTER {task_id}"]

    def start(self, args):
        if len(args) != 2:
            return self._error("SYNTAX")
        task_id, minute_text = args
        minute = parse_uint(minute_text, MAX_MINUTE)
        if not valid_id(task_id) or minute is None:
            return self._error("SYNTAX")
        task = self.registry.get(task_id)
        if task is None:
            return self._error("NOT_FOUND")
        if task.running:
            return self._error("STATE")
        self._record()
        task.running = True
        task.started = minute
        return True, [f"OK START {task_id} {minute}"]

    def stop(self, args):
        if len(args) != 2:
            return self._error("SYNTAX")
        task_id, minute_text = args
        minute = parse_uint(minute_text, MAX_MINUTE)
        if not valid_id(task_id) or minute is None:
            return self._error("SYNTAX")
        task = self.registry.get(task_id)
        if task is None:
            return self._error("NOT_FOUND")
        if not task.running:
            return self._error("STATE")
        if minute < task.started:
            return self._error("RANGE")
        elapsed = minute - task.started
        self._record()
        task.actual += elapsed
        task.sessions += 1
        task.running = False
        task.started = -1
        return True, [f"OK STOP {task_id} {elapsed} {task.actual}"]

    def remove(self, args):
        if len(args) != 1:
            return self._error("SYNTAX")
        task_id = args[0]
        if not valid_id(task_id):
            return self._error("SYNTAX")
        if not self.registry.has(task_id):
            return self._error("NOT_FOUND")
        self._record()
        self.registry.remove(task_id)
        return True, [f"OK REMOVE {task_id}"]

    def rollback(self, args):
        if len(args) != 1:
            return self._error("SYNTAX")
        requested = parse_uint(args[0], MAX_ROLLBACK)
        if requested is None:
            return self._error("SYNTAX")
        applied, snapshot = self.journal.rewind(requested)
        if applied > 0:
            self.registry.restore(snapshot)
        return True, [f"OK ROLLBACK {requested} {applied}"]

    def report(self, args):
        if len(args) != 1:
            return self._error("SYNTAX")
        selector = args[0]
        if selector == "ALL":
            return True, [summary_line(self.registry.all_tasks())]
        if not valid_id(selector):
            return self._error("SYNTAX")
        task = self.registry.get(selector)
        if task is None:
            return self._error("NOT_FOUND")
        return True, [report_line(task)]

    def leaderboard(self, args):
        if len(args) != 2:
            return self._error("SYNTAX")
        selector, limit_text = args
        if selector != "ALL" and not valid_category(selector):
            return self._error("SYNTAX")
        limit = parse_uint(limit_text, MAX_LEADERBOARD)
        if limit is None:
            return self._error("SYNTAX")
        selected = filter_category(self.registry.all_tasks(), selector)
        ranked = top_tasks(selected, limit)
        lines = [leaderboard_header(selector, len(ranked))]
        for position, task in enumerate(ranked, start=1):
            lines.append(rank_line(position, task))
        return True, lines

    def handle(self, command, args):
        """Route a decoded command, returning success plus output lines."""
        routes = {
            "REGISTER": self.register,
            "START": self.start,
            "STOP": self.stop,
            "REMOVE": self.remove,
            "ROLLBACK": self.rollback,
            "REPORT": self.report,
            "LEADERBOARD": self.leaderboard,
        }
        route = routes.get(command)
        if route is None:
            return self._error("UNKNOWN")
        return route(args)
