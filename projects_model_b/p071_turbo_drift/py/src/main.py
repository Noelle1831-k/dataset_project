"""Turbo Drift stdin/stdout command router."""

import sys
from lexer import tokenize, require_keys, decode_int, LexError
from registry import Registry
from journal import JournalLog, JournalError
from ops import OperationEngine, OperationError
from search import leaderboard
from metrics import MetricsCalculator, render_report, render_rank

class TurboDriftApp:
    """Owns the garage state and dispatches one parsed line at a time."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog(self.registry)
        self.engine = OperationEngine(self.registry, self.journal)
        self.metrics = MetricsCalculator()

    def handle(self, line):
        """Return output lines and whether the CLI should stop."""
        parsed = tokenize(line)
        if parsed is None:
            return ([], False)
        command = parsed.command
        fields = parsed.fields
        if command in ("EXIT", "QUIT"):
            return ([], True)
        if command == "REGISTER":
            data = self.engine.register(fields)
            return (["OK REGISTER car=" + data["car"]], False)
        if command == "TUNE":
            data = self.engine.tune(fields)
            return (["OK TUNE car={0} power={1} grip={2}".format(
                data["car"], data["power"], data["grip"])], False)
        if command == "RUN":
            data = self.engine.run(fields)
            return (["OK RUN car={0} score={1} best={2} runs={3}".format(
                data["car"], data["score"], data["best"], data["runs"])], False)
        if command == "ROLLBACK":
            require_keys(fields, ("steps",))
            steps = decode_int(fields["steps"])
            if steps < 1 or steps > 1000:
                raise OperationError("BAD_ARG")
            restored = self.engine.rollback(steps)
            return (["OK ROLLBACK restored=" + str(restored)], False)
        if command == "LEADERBOARD":
            return (self.show_board(fields), False)
        if command == "REPORT":
            require_keys(fields, ())
            if self.registry.count() == 0:
                raise OperationError("EMPTY")
            stats = self.metrics.compute(self.registry.all_cars(), self.registry.run_count())
            return ([render_report(stats)], False)
        raise OperationError("UNKNOWN_COMMAND", command)

    def show_board(self, fields):
        """Validate LEADERBOARD filters and render the selected rows."""
        require_keys(fields, ("limit",), ("min_score", "car"))
        limit = decode_int(fields["limit"])
        min_score = decode_int(fields.get("min_score", "0"))
        car_id = fields.get("car")
        if limit < 1 or limit > 256 or min_score < 0 or min_score > 1_000_000:
            raise OperationError("BAD_ARG")
        if self.registry.count() == 0:
            raise OperationError("EMPTY")
        rows = leaderboard(self.registry.all_cars(), limit, min_score, car_id)
        lines = ["LEADERBOARD count=" + str(len(rows))]
        for row in rows:
            lines.append(render_rank(row))
        return lines

def run_cli():
    """Process stdin until EOF or an explicit exit command."""
    app = TurboDriftApp()
    for raw_line in sys.stdin:
        try:
            lines, stop = app.handle(raw_line)
            for line in lines:
                print(line)
            if stop:
                break
        except (LexError, OperationError, JournalError) as exc:
            print("ERR " + exc.code)
        except (ValueError, TypeError):
            print("ERR SYNTAX")
        except Exception:
            print("ERR SYNTAX")
    return 0

if __name__ == "__main__":
    sys.exit(run_cli())
