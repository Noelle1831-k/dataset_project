"""Command router and stdin -> stdout execution loop."""

import sys

import parser
import store
import mutations
import history
import query
import ranking
import analytics


class Engine:
    """Holds the live game plus its undo stack."""

    def __init__(self):
        self.game = None
        self.hist = history.History()

    def needs_game(self):
        return self.game is None

    def cmd_init(self, args):
        if len(args) != 1:
            return parser.ERR_ARGS
        seed = parser.require_range(args[0], 1, 2147483647)
        if seed is None:
            return parser.ERR_NUM
        self.game = store.Game(seed)
        self.hist.clear()
        return "OK INIT %d" % seed

    def dispatch(self, cmd, args):
        if cmd == "INIT":
            return self.cmd_init(args)
        if cmd == "":
            return parser.ERR_UNKNOWN
        if self.needs_game():
            return parser.ERR_NO_INIT
        if cmd == "TIER":
            return mutations.cmd_tier(self.game, self.hist, args)
        if cmd == "ADD":
            return mutations.cmd_add(self.game, self.hist, args)
        if cmd == "ROLL":
            return mutations.cmd_roll(self.game, self.hist, args)
        if cmd == "STEP":
            return mutations.cmd_step(self.game, self.hist, args)
        if cmd == "UNDO":
            if len(args) != 0:
                return parser.ERR_ARGS
            _, line = history.undo_command(self.game, self.hist)
            return line
        if cmd == "QUERY":
            return query.cmd_query(self.game, args)
        if cmd == "RANK":
            return ranking.cmd_rank(self.game, args)
        if cmd == "STATS":
            if len(args) != 0:
                return parser.ERR_ARGS
            return analytics.stats_line(self.game)
        if cmd == "STATE":
            if len(args) != 0:
                return parser.ERR_ARGS
            return query.report_state(self.game, self.hist)
        return parser.ERR_UNKNOWN


def run(source):
    """Consume every input line, emitting one response per command."""
    engine = Engine()
    for raw in source.splitlines():
        if parser.is_blank(raw):
            continue
        cmd, args = parser.split_head(parser.tokenize(raw))
        if cmd == "QUIT":
            break
        line = engine.dispatch(cmd, args)
        print(line)
    return 0


def main():
    text = sys.stdin.read()
    return run(text)


if __name__ == "__main__":
    sys.exit(main())
