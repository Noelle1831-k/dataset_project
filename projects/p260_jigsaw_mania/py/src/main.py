"""Command router and stdin -> stdout execution loop for Jigsaw Mania."""

import sys

import analytics
import history as history_mod
import mutations
import parser
import query as query_mod
import ranking
import store


class Engine:
    """Holds board plus undo journal and dispatches every command line."""

    def __init__(self):
        self.board = None
        self.journal = history_mod.History()
        self.errors = 0
        self.commands = 0

    def emit(self, lines):
        """Flush one response block to stdout."""
        for line in lines:
            print(line)

    def fail(self, code):
        self.errors += 1
        self.emit(["ERR " + code])

    def run_line(self, line):
        """Execute a single protocol line; returns False when the loop ends."""
        cmd, args = parser.tokenize(line)
        if cmd is None:
            return True
        self.commands += 1
        if cmd == "QUIT":
            return False
        handler = {
            "INIT": self.cmd_init,
            "PLACE": self.cmd_place,
            "ROTATE": self.cmd_rotate,
            "HINT": self.cmd_hint,
            "UNDO": self.cmd_undo,
            "STATE": self.cmd_state,
            "QUERY": self.cmd_query,
            "STATS": self.cmd_stats,
        }.get(cmd)
        if handler is None:
            self.fail("BADCMD")
            return True
        handler(args)
        return True

    def ready(self):
        """Guard used by every command that needs an initialized board."""
        return self.board is not None

    def cmd_init(self, args):
        if not parser.expect_count(args, 2):
            self.fail("ARGS")
            return
        rows = parser.parse_positive(args[0])
        cols = parser.parse_positive(args[1])
        if rows is None or cols is None:
            self.fail("ARGS")
            return
        if rows > 40 or cols > 40:
            self.fail("RANGE")
            return
        self.board = mutations.do_init(self.journal, rows, cols, store)
        self.emit(["OK INIT %d" % (rows * cols)])

    def cmd_place(self, args):
        if not self.ready():
            self.fail("NOINIT")
            return
        if not parser.expect_count(args, 4):
            self.fail("ARGS")
            return
        pid = parser.parse_positive(args[0])
        row = parser.to_int(args[1], None)
        col = parser.to_int(args[2], None)
        if pid is None or row is None or col is None or not parser.is_int(args[3]):
            self.fail("ARGS")
            return
        rot = parser.parse_rotation(args[3])
        if rot is None:
            self.fail("ROT")
            return
        ok, payload = mutations.do_place(self.board, self.journal, pid, row, col, rot)
        if not ok:
            self.fail(payload)
            return
        self.emit(["OK PLACE %d %d %d %d" % payload])

    def cmd_rotate(self, args):
        if not self.ready():
            self.fail("NOINIT")
            return
        if not parser.expect_count(args, 2):
            self.fail("ARGS")
            return
        pid = parser.parse_positive(args[0])
        if pid is None or not parser.is_int(args[1]):
            self.fail("ARGS")
            return
        delta = parser.parse_delta(args[1])
        if delta is None:
            self.fail("ROT")
            return
        ok, payload = mutations.do_rotate(self.board, self.journal, pid, delta)
        if not ok:
            self.fail(payload)
            return
        self.emit(["OK ROTATE %d %d" % payload])

    def cmd_hint(self, args):
        if not self.ready():
            self.fail("NOINIT")
            return
        if not parser.expect_count(args, 1):
            self.fail("ARGS")
            return
        pid = parser.parse_positive(args[0])
        if pid is None:
            self.fail("ARGS")
            return
        ok, payload = mutations.do_hint(self.board, self.journal, pid)
        if not ok:
            self.fail(payload)
            return
        self.emit(["OK HINT %d %d" % payload])

    def cmd_undo(self, args):
        if not self.ready():
            self.fail("NOINIT")
            return
        if not parser.expect_count(args, 1):
            self.fail("ARGS")
            return
        count = parser.parse_positive(args[0])
        if count is None:
            if parser.is_int(args[0]):
                self.fail("RANGE")
            else:
                self.fail("ARGS")
            return
        reverted = self.journal.replay(self.board, mutations, count)
        self.emit(["OK UNDO %d" % reverted])

    def cmd_state(self, args):
        if not self.ready():
            self.fail("NOINIT")
            return
        if len(args) != 0:
            self.fail("ARGS")
            return
        self.emit(analytics.render_board(self.board))

    def cmd_stats(self, args):
        if not self.ready():
            self.fail("NOINIT")
            return
        if len(args) != 0:
            self.fail("ARGS")
            return
        self.emit(analytics.format_stats(self.board, ranking))

    def cmd_query(self, args):
        if not self.ready():
            self.fail("NOINIT")
            return
        if len(args) < 1:
            self.fail("ARGS")
            return
        kind = args[0].upper()
        rest = args[1:]
        if kind == "SLOT":
            self.query_slot(rest)
        elif kind == "PIECE":
            self.query_piece(rest)
        elif kind == "CORRECT":
            self.query_scalar(rest, query_mod.query_correct, "CORRECT")
        elif kind == "EMPTY":
            self.query_scalar(rest, query_mod.query_empty, "EMPTY")
        elif kind == "ROW":
            self.query_row(rest)
        elif kind == "COL":
            self.query_col(rest)
        elif kind == "MISROT":
            self.query_misrot(rest)
        elif kind == "NEIGH":
            self.query_neigh(rest)
        elif kind == "ORDER":
            self.query_order(rest)
        elif kind == "TOP":
            self.query_top(rest)
        else:
            self.fail("BADCMD")

    def query_scalar(self, rest, func, label):
        if len(rest) != 0:
            self.fail("ARGS")
            return
        ok, value = func(self.board)
        if not ok:
            self.fail(value)
            return
        self.emit(["OK QUERY %s %d" % (label, value)])

    def query_slot(self, rest):
        if len(rest) != 2:
            self.fail("ARGS")
            return
        row = parser.to_int(rest[0], None)
        col = parser.to_int(rest[1], None)
        if row is None or col is None:
            self.fail("ARGS")
            return
        ok, payload = query_mod.query_slot(self.board, row, col)
        if not ok:
            self.fail(payload)
            return
        r, c, owner = payload
        token = "." if owner == 0 else str(owner)
        self.emit(["OK QUERY SLOT %d %d %s" % (r, c, token)])

    def query_piece(self, rest):
        if len(rest) != 1:
            self.fail("ARGS")
            return
        pid = parser.parse_positive(rest[0])
        if pid is None:
            self.fail("ARGS")
            return
        ok, payload = query_mod.query_piece(self.board, pid)
        if not ok:
            self.fail(payload)
            return
        self.emit(["OK QUERY PIECE %d %d %d %d %d" % payload])

    def query_row(self, rest):
        if len(rest) != 1:
            self.fail("ARGS")
            return
        row = parser.to_int(rest[0], None)
        if row is None:
            self.fail("ARGS")
            return
        ok, payload = query_mod.query_row(self.board, row)
        if not ok:
            self.fail(payload)
            return
        r, filled, capacity = payload
        self.emit(["OK QUERY ROW %d %d/%d" % (r, filled, capacity)])

    def query_col(self, rest):
        if len(rest) != 1:
            self.fail("ARGS")
            return
        col = parser.to_int(rest[0], None)
        if col is None:
            self.fail("ARGS")
            return
        ok, payload = query_mod.query_col(self.board, col)
        if not ok:
            self.fail(payload)
            return
        c, filled, capacity = payload
        self.emit(["OK QUERY COL %d %d/%d" % (c, filled, capacity)])

    def query_misrot(self, rest):
        if len(rest) != 0:
            self.fail("ARGS")
            return
        found = query_mod.scan_misrotated(self.board)
        if not found:
            self.emit(["OK QUERY MISROT 0"])
            return
        body = " ".join(str(pid) for pid in found)
        self.emit(["OK QUERY MISROT %d %s" % (len(found), body)])

    def query_neigh(self, rest):
        if len(rest) != 2:
            self.fail("ARGS")
            return
        row = parser.to_int(rest[0], None)
        col = parser.to_int(rest[1], None)
        if row is None or col is None:
            self.fail("ARGS")
            return
        if self.board.index_of(row, col) < 0:
            self.fail("RANGE")
            return
        occupied = 0
        for _, _, owner in query_mod.scan_neighbours(self.board, row, col):
            if owner != 0:
                occupied += 1
        self.emit(["OK QUERY NEIGH %d" % occupied])

    def query_order(self, rest):
        if len(rest) != 0:
            self.fail("ARGS")
            return
        ordered = ranking.ordered_pieces(self.board)
        self.emit(["OK QUERY ORDER " + " ".join(str(pid) for pid in ordered)])

    def query_top(self, rest):
        if len(rest) != 1:
            self.fail("ARGS")
            return
        limit = parser.parse_nonneg(rest[0])
        if limit is None:
            self.fail("ARGS")
            return
        kept = ranking.top_k_by_rotation(self.board, limit)
        if not kept:
            self.emit(["OK QUERY TOP -"])
            return
        self.emit(["OK QUERY TOP " + " ".join(str(pid) for pid in kept)])


def main():
    """Read stdin line by line; EOF and QUIT both exit with status 0."""
    engine = Engine()
    for raw in sys.stdin:
        if not engine.run_line(raw):
            break
    return 0


if __name__ == "__main__":
    sys.exit(main())
