"""Table-routed stdin/stdout engine for the performance tracker."""

import sys

from lexer import LexError, bounded_int, check_keys, decode_word, metric_name, tokenize
from metrics import compute_report, render_filter, render_leaderboard, render_report
from ops import OperationEngine
from search import entry_text, filter_players, leaderboard


class CliApp:
    """Wire command handlers to the stateful operation engine."""

    def __init__(self):
        self.engine = OperationEngine()
        self.routes = {
            "REGISTER": self.engine.handle_register,
            "UPDATE": self.engine.handle_update,
            "REMOVE": self.engine.handle_remove,
            "ROLLBACK": self.engine.handle_rollback,
            "FILTER": self.handle_filter,
            "LEADERBOARD": self.handle_leaderboard,
            "REPORT": self.handle_report,
        }

    def handle_filter(self, args):
        """Validate selectors, then rank matching athletes."""
        check_keys(args, {"metric", "min", "limit", "sport"}, ("metric",))
        metric = metric_name(args)
        minimum = bounded_int(args, "min", 0, 100, 0)
        limit = bounded_int(args, "limit", 1, 50, 10)
        sport = decode_word(args["sport"]) if "sport" in args else "*"
        players, matched = filter_players(self.engine.registry, metric, minimum, sport, limit)
        return render_filter(metric, minimum, sport, limit, matched, entry_text(players, metric))

    def handle_leaderboard(self, args):
        """Validate rank size, then select the metric leaders."""
        check_keys(args, {"metric", "top"}, ("metric", "top"))
        metric = metric_name(args)
        top = bounded_int(args, "top", 1, 20)
        players, available = leaderboard(self.engine.registry, metric, top)
        return render_leaderboard(metric, top, available, entry_text(players, metric))

    def handle_report(self, args):
        """Render one athlete's statistics and update depth."""
        check_keys(args, {"player"}, ("player",))
        name = decode_word(args["player"])
        player = self.engine.registry.require(name)
        if player is None:
            raise LexError("NOT_FOUND")
        stats = compute_report(player, self.engine.journal.depth(name))
        return render_report(player, stats)

    def dispatch(self, command, args):
        """Route one parsed command or raise a LexError."""
        if command in ("EXIT", "QUIT"):
            check_keys(args, set())
            return "OK EXIT", True
        handler = self.routes.get(command)
        if handler is None:
            raise LexError("SYNTAX")
        return handler(args), False

    def run(self):
        """Read until EOF or an explicit exit command."""
        while True:
            line = sys.stdin.readline()
            if line == "":
                break
            if not line.strip():
                continue
            try:
                command, args = tokenize(line)
                output, stop = self.dispatch(command, args)
                print(output)
                if stop:
                    break
            except LexError as error:
                print(f"ERR {error.code}")
            except (ValueError, KeyError, TypeError):
                print("ERR ARG")


if __name__ == "__main__":
    CliApp().run()
