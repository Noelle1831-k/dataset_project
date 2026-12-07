"""Stateful command operations, policy checks, and mutation journaling."""
from typing import List

from domain import (ERR_ARG, ERR_EXISTS, ERR_FULL, ERR_NOT_FOUND, ERR_NO_RECORD,
                    ERR_RANGE, ERR_SYNTAX, MAX_USERS, METRIC_ORDER, SEX_VALUES,
                    build_user, check_metric, metric_bounds)
from journal import JournalLog
from lexer import ParsedLine, decode_int, is_identifier, validate_keys
from metrics import build_report
from registry import Registry
from search import filter_rows, leaderboard_rows


class OperationEngine:
    """Table-driven dispatcher around one registry and its journal."""

    def __init__(self, registry: Registry, journal: JournalLog) -> None:
        self.registry = registry
        self.journal = journal
        self.handlers = {
            "REGISTER": self.register,
            "LOG": self.log,
            "UPDATE": self.update,
            "REMOVE": self.remove,
            "FILTER": self.filter,
            "LEADERBOARD": self.leaderboard,
            "REPORT": self.report,
            "ROLLBACK": self.rollback,
        }

    def handle(self, parsed: ParsedLine) -> List[str]:
        """Execute a parsed command or return a stable syntax error."""
        handler = self.handlers.get(parsed.command)
        if handler is None:
            return [ERR_SYNTAX]
        return handler(parsed.fields)

    def register(self, fields: dict[str, str]) -> List[str]:
        """Create a validated user and snapshot the successful mutation."""
        err = validate_keys(fields, ("id", "name", "age", "sex"))
        if err is not None:
            return [err]
        uid, name = fields["id"], fields["name"]
        if not is_identifier(uid, 16) or not is_identifier(name, 24):
            return [ERR_ARG]
        age = decode_int(fields["age"])
        if age is None:
            return [ERR_SYNTAX]
        if age < 0 or age > 120:
            return [ERR_RANGE]
        if fields["sex"] not in SEX_VALUES:
            return [ERR_ARG]
        if self.registry.has(uid):
            return [ERR_EXISTS]
        if self.registry.count() >= MAX_USERS:
            return [ERR_FULL]
        self.registry.add(build_user(uid, name, age, fields["sex"]))
        self.journal.capture()
        return ["OK REGISTER id=" + uid]

    def log(self, fields: dict[str, str]) -> List[str]:
        """Append one metric measurement after validation."""
        err = validate_keys(fields, ("id", "metric", "value"))
        if err is not None:
            return [err]
        uid, metric = fields["id"], fields["metric"]
        if not is_identifier(uid, 16):
            return [ERR_ARG]
        value = decode_int(fields["value"])
        if value is None:
            return [ERR_SYNTAX]
        err = check_metric(metric, value)
        if err is not None:
            return [err]
        user = self.registry.get(uid)
        if user is None:
            return [ERR_NOT_FOUND]
        err = user.add_record(metric, value)
        if err is not None:
            return [err]
        self.journal.capture()
        return ["OK LOG id=%s metric=%s value=%d" % (uid, metric, value)]

    def update(self, fields: dict[str, str]) -> List[str]:
        """Replace the latest value for one metric."""
        err = validate_keys(fields, ("id", "metric", "value"))
        if err is not None:
            return [err]
        uid, metric = fields["id"], fields["metric"]
        if not is_identifier(uid, 16):
            return [ERR_ARG]
        value = decode_int(fields["value"])
        if value is None:
            return [ERR_SYNTAX]
        err = check_metric(metric, value)
        if err is not None:
            return [err]
        user = self.registry.get(uid)
        if user is None:
            return [ERR_NOT_FOUND]
        record = user.latest_record(metric)
        if record is None:
            return [ERR_NO_RECORD]
        record.value = value
        self.journal.capture()
        return ["OK UPDATE id=%s metric=%s value=%d" % (uid, metric, value)]

    def remove(self, fields: dict[str, str]) -> List[str]:
        """Delete a user and journal the reduced repository."""
        err = validate_keys(fields, ("id",))
        if err is not None:
            return [err]
        uid = fields["id"]
        if not is_identifier(uid, 16):
            return [ERR_ARG]
        err = self.registry.remove(uid)
        if err is not None:
            return [err]
        self.journal.capture()
        return ["OK REMOVE id=" + uid]

    def filter(self, fields: dict[str, str]) -> List[str]:
        """Render inclusive latest-value filtering with stable ordering."""
        err = validate_keys(fields, ("metric", "min", "max"), ("sort",))
        if err is not None:
            return [err]
        metric = fields["metric"]
        bounds = metric_bounds(metric)
        if bounds is None:
            return [ERR_ARG]
        low, high = decode_int(fields["min"]), decode_int(fields["max"])
        if low is None or high is None:
            return [ERR_SYNTAX]
        if (low < bounds[0] or high > bounds[1] or low > high):
            return [ERR_RANGE]
        order = fields.get("sort", "asc")
        if order not in ("asc", "desc"):
            return [ERR_ARG]
        return filter_rows(self.registry, metric, low, high, order)

    def leaderboard(self, fields: dict[str, str]) -> List[str]:
        """Rank users by their floor-average for a metric."""
        err = validate_keys(fields, ("metric",), ("top",))
        if err is not None:
            return [err]
        metric = fields["metric"]
        if metric_bounds(metric) is None:
            return [ERR_ARG]
        top = 3 if "top" not in fields else decode_int(fields["top"])
        if top is None:
            return [ERR_SYNTAX]
        if top < 1 or top > 10:
            return [ERR_RANGE]
        return leaderboard_rows(self.registry, metric, top)

    def report(self, fields: dict[str, str]) -> List[str]:
        """Produce one user's aggregate health and risk row."""
        err = validate_keys(fields, ("id",))
        if err is not None:
            return [err]
        uid = fields["id"]
        if not is_identifier(uid, 16):
            return [ERR_ARG]
        user = self.registry.get(uid)
        if user is None:
            return [ERR_NOT_FOUND]
        return [build_report(user)]

    def rollback(self, fields: dict[str, str]) -> List[str]:
        """Replay a snapshot and delete newer journal entries."""
        err = validate_keys(fields, ("n",))
        if err is not None:
            return [err]
        steps = decode_int(fields["n"])
        if steps is None:
            return [ERR_SYNTAX]
        if steps < 1 or steps > 64:
            return [ERR_RANGE]
        if not self.journal.rollback(steps):
            return [ERR_RANGE]
        return ["OK ROLLBACK n=%d users=%d" % (steps, self.registry.count())]
