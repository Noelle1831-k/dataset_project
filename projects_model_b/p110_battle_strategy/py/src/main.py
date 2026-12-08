"""Battle Strategy CLI: command table router and stdin/stdout loop."""

import sys

from domain import MAX_UNITS, SIDES, decode_enum, decode_int
from journal import JournalLog
from lexer import LexError, parse_pairs, split_line
from metrics import board_digest, render_units
from ops import OperationEngine
from registry import Registry
from search import filter_units, top_k

REPORT_KEYS = ("id", "side", "zone", "top")
STOP_WORDS = ("EXIT", "QUIT")


class BattleCli:
    """Routes one decoded line at a time against a shared board state."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()
        self.engine = OperationEngine(self.registry, self.journal)

    def report(self, args):
        if not self.registry.initialized():
            raise LexError("STATE")
        if not args:
            return board_digest(self.registry)
        fields = parse_pairs(args, REPORT_KEYS)
        uid = fields.get("id")
        side = decode_enum(fields["side"], SIDES) if "side" in fields else None
        zone = decode_int(fields["zone"], 1, self.registry.zones) if "zone" in fields else None
        limit = decode_int(fields["top"], 1, MAX_UNITS) if "top" in fields else None
        if uid is not None:
            self.registry.require(uid)
        rows = filter_units(self.registry.active_units(), side, zone, uid)
        rows = top_k(rows, limit)
        return render_units(rows)

    def run_line(self, line):
        """Return (output lines, should_stop) for one raw input line."""
        tokens = split_line(line)
        if not tokens:
            return [], False
        head = tokens[0].upper()
        args = tokens[1:]
        if head in STOP_WORDS:
            if args:
                raise LexError("SYNTAX")
            return [], True
        if head == "INIT":
            return self.engine.initialize(args), False
        if head == "DEPLOY":
            return self.engine.deploy(args), False
        if head == "MOVE":
            return self.engine.move(args), False
        if head == "STRIKE":
            return self.engine.strike(args), False
        if head == "ADVANCE":
            return self.engine.advance(args), False
        if head == "UNDO":
            return self.engine.undo(args), False
        if head == "REPORT":
            return self.report(args), False
        raise LexError("SYNTAX")


def main(argv=None):
    cli = BattleCli()
    out = sys.stdout
    for line in sys.stdin:
        try:
            lines, stop = cli.run_line(line)
        except LexError as exc:
            out.write("ERR %s\n" % exc.code)
            continue
        for text in lines:
            out.write(text + "\n")
        if stop:
            break
    out.flush()
    return 0


if __name__ == "__main__":
    sys.exit(main())
