"""Command router and stdin -> stdout execution loop."""

import sys

from store import Store
from history import History, do_undo
from mutations import do_add_exp, do_add_trial, do_set_state, do_reset
from query import do_list_exp
from ranking import do_top_exp
from analytics import do_stats


class Engine:
    def __init__(self):
        self.store = Store()
        self.hist = History()

    def dispatch(self, line):
        parts = line.split()
        if len(parts) == 0:
            return []
        cmd = parts[0]
        if cmd == "ADD_EXP":
            return do_add_exp(self.store, self.hist, parts)
        if cmd == "ADD_TRIAL":
            return do_add_trial(self.store, self.hist, parts)
        if cmd == "SET_STATE":
            return do_set_state(self.store, self.hist, parts)
        if cmd == "UNDO":
            return do_undo(self.store, self.hist, parts)
        if cmd == "LIST_EXP":
            return do_list_exp(self.store, parts)
        if cmd == "TOP_EXP":
            return do_top_exp(self.store, parts)
        if cmd == "STATS":
            return do_stats(self.store, parts)
        if cmd == "RESET":
            return do_reset(self.store, self.hist)
        return ["ERR UNKNOWN"]


def main():
    engine = Engine()
    out = []
    for raw in sys.stdin:
        line = raw.strip()
        if len(line) == 0:
            continue
        if line == "QUIT" or line == "EOF":
            break
        for row in engine.dispatch(line):
            out.append(row)
    if len(out) > 0:
        sys.stdout.write("\n".join(out) + "\n")
    return 0


if __name__ == "__main__":
    sys.exit(main())
