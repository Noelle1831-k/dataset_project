"""Command router and stdin->stdout loop for the civilization simulator."""

import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

from domain import DomainError, MAX_LEVEL, STRUCT_TYPES, era_name, new_state
from journal import Journal, JournalError
from lexer import (
    LexError,
    parse_choice,
    parse_ident,
    parse_int,
    parse_line,
    tokenize,
)
from metrics import report_lines
from ops import OperationEngine, resource_tail
from registry import Registry
from search import ORDERS, SORT_KEYS, filter_items, render_row, sort_items, take_top

ALLOWED = {
    "INIT": {"era", "food", "wood", "stone", "gold"},
    "BUILD": {"id", "type"},
    "UPGRADE": {"id"},
    "DEMOLISH": {"id"},
    "TICK": {"n"},
    "ROLLBACK": {"n"},
    "QUERY": {"type", "min_level", "sort", "order", "k", "mode"},
}
REQUIRED = {
    "INIT": (),
    "BUILD": ("id", "type"),
    "UPGRADE": ("id",),
    "DEMOLISH": ("id",),
    "TICK": (),
    "ROLLBACK": (),
    "QUERY": (),
}
RES_DEFAULTS = {"food": 120, "wood": 80, "stone": 60, "gold": 40}


class Cli:
    """Holds the live world and routes one decoded command at a time."""

    def __init__(self):
        self.state = None
        self.reg = Registry()
        self.journal = Journal()
        self.engine = None
        self.routes = {
            "INIT": self.cmd_init,
            "BUILD": self.cmd_build,
            "UPGRADE": self.cmd_upgrade,
            "DEMOLISH": self.cmd_demolish,
            "TICK": self.cmd_tick,
            "ROLLBACK": self.cmd_rollback,
            "QUERY": self.cmd_query,
        }

    def _require_state(self):
        if self.state is None:
            raise DomainError("NOT_INIT")

    def _mutate(self, label, action):
        """Record a checkpoint, run the mutation and discard it on failure."""
        self._require_state()
        self.journal.record(label, self.state, self.reg.all())
        try:
            return action()
        except Exception:
            self.journal.entries.pop()
            raise

    def cmd_init(self, fields):
        era = parse_int(fields.get("era", "1"), 1, 3)
        res = {}
        for key in RES_DEFAULTS:
            res[key] = parse_int(fields.get(key, str(RES_DEFAULTS[key])), 0, 1_000_000_000)
        self.state = new_state(era, res)
        self.reg = Registry()
        self.journal.clear()
        self.engine = OperationEngine(self.state, self.reg)
        return ["INIT turn=0 era=%s %s" % (era_name(era), resource_tail(self.state))]

    def cmd_build(self, fields):
        sid = parse_ident(fields["id"])
        stype = parse_choice(fields["type"], STRUCT_TYPES)
        line = self._mutate("build:%s" % sid, lambda: self.engine.build(sid, stype))
        return [line]

    def cmd_upgrade(self, fields):
        sid = parse_ident(fields["id"])
        line = self._mutate("upgrade:%s" % sid, lambda: self.engine.upgrade(sid))
        return [line]

    def cmd_demolish(self, fields):
        sid = parse_ident(fields["id"])
        line = self._mutate("demolish:%s" % sid, lambda: self.engine.demolish(sid))
        return [line]

    def cmd_tick(self, fields):
        turns = parse_int(fields.get("n", "1"), 1, 200)
        return self._mutate("tick:%d" % turns, lambda: self.engine.tick(turns))

    def cmd_rollback(self, fields):
        count = parse_int(fields.get("n", "1"), 1, 64)
        self._require_state()
        state, items, label = self.journal.rollback(count)
        self.state = state
        self.reg.replace(items)
        self.engine = OperationEngine(self.state, self.reg)
        return [
            "ROLLBACK restored=%d label=%s turn=%d structures=%d"
            % (count, label, state["turn"], len(items))
        ]

    def cmd_query(self, fields):
        self._require_state()
        mode = fields.get("mode", "list")
        if mode == "report":
            return report_lines(self.state, self.reg.all())
        if mode != "list":
            raise DomainError("ARG", mode)
        stype = fields.get("type")
        if stype is not None:
            stype = parse_choice(stype, STRUCT_TYPES)
        min_level = parse_int(fields["min_level"], 1, MAX_LEVEL) if "min_level" in fields else None
        sort_key = fields.get("sort", "id")
        parse_choice(sort_key, SORT_KEYS)
        order = fields.get("order", "asc")
        parse_choice(order, ORDERS)
        k = parse_int(fields["k"], 1, 64) if "k" in fields else 0
        items = filter_items(self.reg.all(), stype, min_level)
        items = sort_items(items, sort_key, order, self.state["era"])
        items = take_top(items, k)
        lines = ["QUERY count=%d total=%d" % (len(items), self.reg.count())]
        for st in items:
            lines.append(render_row(st, self.state["era"]))
        return lines

    def handle_line(self, raw):
        """Decode and execute one line; never raises to the loop."""
        tokens = tokenize(raw)
        if not tokens:
            return [], False
        verb = tokens[0].upper()
        if verb in ("EXIT", "QUIT"):
            return [], True
        if verb not in ALLOWED:
            return ["ERR SYNTAX"], False
        try:
            _, fields = parse_line(raw, ALLOWED[verb], REQUIRED[verb])
            return self.routes[verb](fields), False
        except (LexError, DomainError, JournalError) as exc:
            return ["ERR %s" % exc.code], False
        except Exception:
            return ["ERR INTERNAL"], False


def main():
    """Read stdin line by line, echo canonical output lines, exit 0."""
    cli = Cli()
    for raw in sys.stdin:
        lines, stop = cli.handle_line(raw)
        for line in lines:
            print(line)
        if stop:
            break
    return 0


if __name__ == "__main__":
    sys.exit(main())
