"""Table-driven stdin/stdout command router for the hunter guild."""
import sys

from journal import JournalLog
from lexer import LexError, parse_line
from metrics import MetricsCalculator
from ops import OperationEngine
from registry import Repository
from search import filter_targets, leaderboard


class GuildCLI:
    """Wires the eight engine modules into one deterministic process."""

    def __init__(self):
        self.repository = Repository()
        self.journal = JournalLog()
        self.ops = OperationEngine(self.repository, self.journal)
        self.metrics = MetricsCalculator()

    def dispatch(self, command, args):
        """Return (output lines, stop flag) for one parsed command."""
        if command in ("EXIT", "QUIT"):
            if args:
                raise LexError("BAD_ARG")
            return [], True
        if command == "REGISTER":
            return self.ops.register(args), False
        if command == "HUNT":
            return self.ops.hunt(args), False
        if command == "CRAFT":
            return self.ops.craft(args), False
        if command == "ROLLBACK":
            return self.ops.rollback(args), False
        if command == "FILTER":
            return filter_targets(self.repository, args), False
        if command == "LEADERBOARD":
            return leaderboard(self.repository, args), False
        if command == "REPORT":
            return self.metrics.report(self.repository, self.journal, args), False
        raise LexError("UNKNOWN_CMD")

    def run(self):
        """Consume every stdin line, keeping recoverable errors non-fatal."""
        for raw_line in sys.stdin:
            try:
                parsed = parse_line(raw_line)
                if parsed is None:
                    continue
                command, args = parsed
                lines, stop = self.dispatch(command, args)
                for line in lines:
                    print(line)
                if stop:
                    return 0
            except LexError as error:
                print(f"ERR {error.code}")
        return 0


def main():
    """CLI entrypoint."""
    return GuildCLI().run()


if __name__ == "__main__":
    sys.exit(main())
