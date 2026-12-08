"""Stateful command policy, validation, and racing operations."""

from domain import make_racer, normalise_car, normalise_id
from journal import JournalLog
from lexer import parse_line, parse_uint, require_keys
from registry import Registry
import metrics
import search


class OperationEngine:
    """Dispatch commands against one garage and its mutation journal."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()

    @staticmethod
    def _number(parsed, key: str, low: int, high: int):
        value = parse_uint(parsed.params[key])
        if value is None or value < low or value > high:
            return None
        return value

    def _record(self, event: str, ident: str) -> None:
        self.journal.record(event, ident, self.registry)
        self.registry.bump_revision()

    def execute(self, line: str):
        """Execute one line and return (output lines, should_stop)."""
        parsed = parse_line(line)
        if parsed is None:
            return [], False
        if parsed.error is not None:
            return ["ERR SYNTAX"], False
        command = parsed.command
        if command in ("EXIT", "QUIT"):
            return ([], True) if not parsed.params else (["ERR SYNTAX"], False)
        if command == "REGISTER":
            return self._register(parsed), False
        if command == "RUN":
            return self._run(parsed), False
        if command == "RETIRE":
            return self._retire(parsed), False
        if command == "FILTER":
            return self._filter(parsed), False
        if command == "REPORT":
            return self._report(parsed), False
        if command == "ROLLBACK":
            return self._rollback(parsed), False
        return ["ERR UNKNOWN"], False

    def _register(self, parsed) -> list:
        if not require_keys(parsed, ("id", "car", "speed", "grip")):
            return ["ERR SYNTAX"]
        ident = normalise_id(parsed.params["id"])
        car = normalise_car(parsed.params["car"])
        speed = self._number(parsed, "speed", 80, 400)
        grip = self._number(parsed, "grip", 0, 100)
        if ident is None or car is None or speed is None or grip is None:
            return ["ERR BAD_ARG"]
        if self.registry.get(ident) is not None:
            return ["ERR DUP_ID"]
        self._record("REGISTER", ident)
        self.registry.register(make_racer(ident, car, speed, grip))
        return [f"OK REGISTER id={ident}"]

    def _run(self, parsed) -> list:
        if not require_keys(parsed, ("id", "laps", "boost")):
            return ["ERR SYNTAX"]
        ident = normalise_id(parsed.params["id"])
        laps = self._number(parsed, "laps", 1, 60)
        boost = self._number(parsed, "boost", 0, 40)
        if ident is None or laps is None or boost is None:
            return ["ERR BAD_ARG"]
        racer = self.registry.get(ident)
        if racer is None:
            return ["ERR NOT_FOUND"]
        self._record("RUN", ident)
        result = racer.apply_run(laps, boost)
        return [
            "OK RUN id={id} score={score} lap={lap} points={points} status={status}".format(
                **result
            )
        ]

    def _retire(self, parsed) -> list:
        if not require_keys(parsed, ("id",)):
            return ["ERR SYNTAX"]
        ident = normalise_id(parsed.params["id"])
        if ident is None:
            return ["ERR BAD_ARG"]
        if self.registry.get(ident) is None:
            return ["ERR NOT_FOUND"]
        self._record("RETIRE", ident)
        self.registry.remove(ident)
        return [f"OK RETIRE id={ident}"]

    def _filter(self, parsed) -> list:
        if not require_keys(parsed, (), ("min_speed", "car", "top", "sort")):
            return ["ERR SYNTAX"]
        min_speed = 0
        if "min_speed" in parsed.params:
            min_speed = self._number(parsed, "min_speed", 0, 400)
            if min_speed is None:
                return ["ERR BAD_ARG"]
        car = None
        if "car" in parsed.params:
            car = normalise_car(parsed.params["car"])
            if car is None:
                return ["ERR BAD_ARG"]
        top = 0
        if "top" in parsed.params:
            top = self._number(parsed, "top", 1, 100)
            if top is None:
                return ["ERR BAD_ARG"]
        sort_key = parsed.params.get("sort", "points")
        if sort_key not in ("points", "speed", "grip", "id", "best"):
            return ["ERR BAD_ARG"]
        rows = search.apply_filter(
            self.registry.all_racers(), min_speed, car, top, sort_key
        )
        lines = [metrics.render_row(racer) for racer in rows]
        return lines + [f"END count={len(rows)}"]

    def _report(self, parsed) -> list:
        if not require_keys(parsed, ()):
            return ["ERR SYNTAX"]
        summary = metrics.calculate(self.registry.all_racers())
        return metrics.render_report(
            summary, self.registry.total_runs(), self.registry.total_points()
        )

    def _rollback(self, parsed) -> list:
        if not require_keys(parsed, (), ("steps",)):
            return ["ERR SYNTAX"]
        steps = 1
        if "steps" in parsed.params:
            steps = self._number(parsed, "steps", 1, 100)
            if steps is None:
                return ["ERR BAD_ARG"]
        state = self.journal.rollback(steps)
        if state is None:
            return ["ERR NO_HISTORY"]
        self.registry.restore(state)
        return [f"OK ROLLBACK steps={steps} rev={state['rev']}"]
