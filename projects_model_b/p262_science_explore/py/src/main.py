"""Table-driven command router and stdin -> stdout loop for the lab engine."""
import sys

from domain import DOMAINS, INSTRUMENTS, DomainError
from journal import JournalLog
from lexer import (
    LexError,
    decode_id,
    decode_int,
    decode_keyword,
    expect_arity,
    split_line,
)
from metrics import format_rank_row, format_scan_row, format_stats
from ops import OperationEngine
from registry import Registry
from search import filter_sessions, leaderboard

CALIBRATION_HIGH = 10000
RANK_LIMIT = 20
EXIT_VERBS = ("EXIT", "QUIT")


class LabCLI:
    """Holds the live laboratory state and dispatches decoded commands."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()
        self.engine = OperationEngine(self.registry, self.journal)
        self.table = {
            "REGISTER": self.handle_register,
            "MEASURE": self.handle_measure,
            "AMEND": self.handle_amend,
            "DISCARD": self.handle_discard,
            "ROLLBACK": self.handle_rollback,
            "SCAN": self.handle_scan,
            "RANK": self.handle_rank,
            "STATS": self.handle_stats,
        }

    def handle_register(self, tokens):
        expect_arity(tokens, 5)
        sid = decode_id(tokens[1])
        domain = decode_keyword(tokens[2], DOMAINS, "BAD_DOMAIN")
        instrument = decode_keyword(tokens[3], INSTRUMENTS, "BAD_INSTRUMENT")
        calibration = decode_int(tokens[4], 0, CALIBRATION_HIGH, "RANGE")
        return self.engine.register(sid, domain, instrument, calibration)

    def handle_measure(self, tokens):
        expect_arity(tokens, 3)
        sid = decode_id(tokens[1])
        value = decode_int(tokens[2], -1000, 1000, "RANGE")
        return self.engine.measure(sid, value)

    def handle_amend(self, tokens):
        expect_arity(tokens, 4)
        sid = decode_id(tokens[1])
        index = decode_int(tokens[2], 1, 12, "RANGE")
        value = decode_int(tokens[3], -1000, 1000, "RANGE")
        return self.engine.amend(sid, index, value)

    def handle_discard(self, tokens):
        expect_arity(tokens, 2)
        return self.engine.discard(decode_id(tokens[1]))

    def handle_rollback(self, tokens):
        expect_arity(tokens, 2)
        steps = decode_int(tokens[1], 1, 256, "RANGE")
        return self.engine.rollback(steps)

    def handle_scan(self, tokens):
        expect_arity(tokens, 4)
        domain = decode_keyword(tokens[1], DOMAINS, "BAD_DOMAIN")
        low = decode_int(tokens[2], 0, CALIBRATION_HIGH, "RANGE")
        high = decode_int(tokens[3], 0, CALIBRATION_HIGH, "RANGE")
        if low > high:
            raise LexError("RANGE", "window")
        rows = filter_sessions(self.registry, domain, low, high)
        lines = ["SCAN %d" % (len(rows))]
        for session in rows:
            lines.append(format_scan_row(session))
        return lines

    def handle_rank(self, tokens):
        expect_arity(tokens, 2)
        limit = decode_int(tokens[1], 1, RANK_LIMIT, "RANGE")
        rows = leaderboard(self.registry, limit)
        lines = ["RANK %d" % (len(rows))]
        for position, session in enumerate(rows, 1):
            lines.append(format_rank_row(position, session))
        return lines

    def handle_stats(self, tokens):
        expect_arity(tokens, 1)
        return format_stats(self.registry)

    def handle_line(self, raw):
        """Decode one line; returns output lines or None when the loop stops."""
        tokens = split_line(raw)
        if not tokens:
            return []
        verb = tokens[0].upper()
        if verb in EXIT_VERBS:
            return None
        handler = self.table.get(verb)
        if handler is None:
            return ["ERR UNKNOWN_CMD"]
        try:
            return handler(tokens)
        except (LexError, DomainError) as exc:
            return ["ERR " + exc.code]


def run(stream, out):
    cli = LabCLI()
    for raw in stream:
        lines = cli.handle_line(raw)
        if lines is None:
            break
        for line in lines:
            out.write(line + "\n")
    return 0


def main():
    try:
        return run(sys.stdin, sys.stdout)
    except (BrokenPipeError, KeyboardInterrupt):
        return 0


if __name__ == "__main__":
    sys.exit(main())
