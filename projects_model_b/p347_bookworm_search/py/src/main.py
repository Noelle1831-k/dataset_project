"""Command router and stdin -> stdout engine loop."""
import sys

from domain import build_book
from journal import JournalLog
from lexer import FIELD_KEYS, LexError, parse_int, parse_pairs, split_command, split_pipe, valid_id
from metrics import MetricsCalculator, select_population
from ops import OperationEngine
from registry import Repository
from search import run_leaderboard, run_search

STOP_VERBS = ("EXIT", "QUIT")
VERBS = (
    "REGISTER", "UPDATE", "REMOVE", "SEARCH", "LEADERBOARD", "REPORT", "ROLLBACK",
)


class Engine:
    """Holds the shared repository, journal and operation facade."""

    def __init__(self):
        self.repo = Repository()
        self.journal = JournalLog()
        self.ops = OperationEngine(self.repo, self.journal)

    def handle(self, verb, tail):
        """Dispatch one parsed command; return (lines, stop_flag)."""
        if verb in STOP_VERBS:
            if tail.strip():
                raise LexError("SYNTAX", "exit takes no argument")
            return [], True
        if verb == "REGISTER":
            return [self.ops.register(build_book(split_pipe(tail)))], False
        if verb == "UPDATE":
            return [self.do_update(tail)], False
        if verb == "REMOVE":
            return [self.do_remove(tail)], False
        if verb == "SEARCH":
            return run_search(self.repo, tail.split()), False
        if verb == "LEADERBOARD":
            return run_leaderboard(self.repo, tail.split()), False
        if verb == "REPORT":
            population = select_population(self.repo.all_books(), tail.split())
            return MetricsCalculator(population).render(), False
        if verb == "ROLLBACK":
            return self.do_rollback(tail), False
        raise LexError("UNKNOWN_CMD", verb)

    def do_update(self, tail):
        """Parse `UPDATE <id> field=value...` and apply the patch."""
        tokens = tail.split()
        if len(tokens) < 2:
            raise LexError("SYNTAX", "update arity")
        bid = tokens[0]
        if not valid_id(bid):
            raise LexError("BAD_ARG", "id")
        patch = parse_pairs(tokens[1:], FIELD_KEYS)
        if not patch:
            raise LexError("BAD_ARG", "empty patch")
        return self.ops.update(bid, patch)

    def do_remove(self, tail):
        """Parse a strict single-identifier REMOVE."""
        tokens = tail.split()
        if len(tokens) != 1 or not valid_id(tokens[0]):
            raise LexError("BAD_ARG", "id")
        return self.ops.remove(tokens[0])

    def do_rollback(self, tail):
        """Parse `ROLLBACK n=<k>` and return the replay lines."""
        pairs = parse_pairs(tail.split(), ("n",))
        if "n" not in pairs:
            raise LexError("BAD_ARG", "n")
        steps = parse_int(pairs["n"], 1, 10000, "n")
        applied, lines = self.ops.rollback(steps)
        return ["OK {}".format(applied)] + lines


def run_stream(stream):
    """Read lines until EOF/EXIT, emitting one reply block per command."""
    engine = Engine()
    for raw in stream:
        line = raw.strip()
        if not line:
            continue
        try:
            verb, tail = split_command(line)
            lines, stop = engine.handle(verb, tail)
            for out in lines:
                sys.stdout.write(out + "\n")
            if stop:
                break
        except LexError as err:
            sys.stdout.write("ERR " + err.code + "\n")


def main():
    """CLI entry point."""
    run_stream(sys.stdin)
    return 0


if __name__ == "__main__":
    sys.exit(main())
