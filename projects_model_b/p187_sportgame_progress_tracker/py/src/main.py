"""Table-routed stdin/stdout CLI entrypoint."""

import sys

from domain import DomainError, MUTATING_COMMANDS, QUERY_COMMANDS, validate_sport
from lexer import LexError, parse_line, read_bounded, read_id, require_exact, require_optional
from metrics import MetricsCalculator
from ops import OperationEngine, Outcome
from search import RankingService


class CommandRouter:
    """Dispatches validated commands to service modules."""

    def __init__(self):
        self.operations = OperationEngine()
        self.ranking = RankingService(self.operations.repository)
        self.metrics = MetricsCalculator()

    def handle(self, command, params):
        """Route one parsed command and normalize protocol failures."""
        try:
            if command in ("EXIT", "QUIT"):
                require_exact(params, ())
                return Outcome(True, [], stop=True)
            if command in MUTATING_COMMANDS:
                return self._mutate(command, params)
            if command in QUERY_COMMANDS:
                return self._query(command, params)
            return Outcome(False, error="UNKNOWN_CMD")
        except LexError as exc:
            return Outcome(False, error=exc.code)
        except DomainError as exc:
            return Outcome(False, error=exc.code)

    def _mutate(self, command, params):
        """Decode mutation arguments before invoking the operation engine."""
        if command == "REGISTER":
            require_exact(params, ("athlete", "sport"))
            clean = {"athlete": read_id(params["athlete"]),
                     "sport": validate_sport(params["sport"])}
            return self.operations.apply_register(clean)
        if command in ("LOG", "UPDATE"):
            require_exact(params, ("athlete", "game", "score", "minutes"))
            clean = {
                "athlete": read_id(params["athlete"]),
                "game": read_id(params["game"]),
                "score": read_bounded(params["score"], 0, 1000),
                "minutes": read_bounded(params["minutes"], 1, 600),
            }
            if command == "LOG":
                return self.operations.apply_log(clean)
            return self.operations.apply_update(clean)
        if command == "REMOVE":
            require_exact(params, ("athlete", "game"))
            clean = {"athlete": read_id(params["athlete"]),
                     "game": read_id(params["game"])}
            return self.operations.apply_remove(clean)
        require_exact(params, ("steps",))
        return self.operations.apply_rollback({"steps": read_bounded(params["steps"], 1, 100)})

    def _query(self, command, params):
        """Execute read-only reports and rankings."""
        if command == "REPORT":
            require_exact(params, ("athlete",))
            athlete = self.operations.repository.lookup(read_id(params["athlete"]))
            stats = self.metrics.calculate(athlete.records)
            return Outcome(True, [self.metrics.format_report(athlete, stats)])
        require_optional(params, ("sport",), ("limit",))
        sport = validate_sport(params["sport"])
        limit = read_bounded(params.get("limit", "3"), 1, 20)
        total, rows = self.ranking.leaderboard(sport, limit)
        return Outcome(True, self.metrics.format_rank(sport, total, rows))

    def run(self):
        """Consume stdin lines until EOF or an explicit stop command."""
        for raw in sys.stdin:
            try:
                parsed = parse_line(raw)
            except LexError as exc:
                print("ERR {}".format(exc.code))
                continue
            if parsed is None:
                continue
            result = self.handle(parsed[0], parsed[1])
            for line in result.lines:
                print(line)
            if result.error:
                print("ERR {}".format(result.error))
            if result.stop:
                break
        return 0


if __name__ == "__main__":
    sys.exit(CommandRouter().run())
