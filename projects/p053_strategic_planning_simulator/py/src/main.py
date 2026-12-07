"""Command router and stdin -> stdout execution loop."""

import sys

from history import History
from store import Store
from mutations import op_add, op_update, op_delete, op_step
from query import op_list, op_query
from ranking import op_top
from analytics import op_eval, op_stats
from parser import cmd_and_args


class Engine:
    def __init__(self):
        self.store = Store()
        self.history = History()

    def dispatch(self, cmd, args):
        if cmd == "INIT":
            return self.do_init(args)
        if cmd == "UNDO":
            return self.do_undo(args)
        handler = self.mutating(cmd)
        if handler is not None:
            return self.run_mutation(handler, args)
        if cmd == "LIST":
            return op_list(self.store, args)
        if cmd == "QUERY":
            return op_query(self.store, args)
        if cmd == "TOP":
            return op_top(self.store, args)
        if cmd == "EVAL":
            return op_eval(self.store, args)
        if cmd == "STATS":
            return op_stats(self.store, args)
        return ["ERR CMD"]

    def mutating(self, cmd):
        if cmd == "ADD":
            return op_add
        if cmd == "UPDATE":
            return op_update
        if cmd == "DELETE":
            return op_delete
        if cmd == "STEP":
            return op_step
        return None

    def run_mutation(self, handler, args):
        snap = self.store.snapshot()
        result = handler(self.store, args)
        if result.startswith("ERR"):
            return [result]
        self.history.push(snap)
        return [result]

    def do_init(self, args):
        if len(args) != 1:
            return ["ERR ARG"]
        budget = text_int(args[0])
        if budget is None:
            return ["ERR ARG"]
        if budget < 0 or budget > 1000000000:
            return ["ERR RANGE"]
        self.store.reset(budget)
        self.history.clear()
        return ["OK INIT"]

    def do_undo(self, args):
        if args:
            return ["ERR ARG"]
        if not self.history.undo(self.store):
            return ["ERR EMPTY"]
        return ["OK UNDO"]


def text_int(text):
    if not text:
        return None
    start = 1 if text[0] == "-" else 0
    if len(text) == start:
        return None
    for i in range(start, len(text)):
        if text[i] < "0" or text[i] > "9":
            return None
    return int(text)


def main():
    engine = Engine()
    for raw in sys.stdin:
        line = raw.strip()
        if not line:
            continue
        cmd, args = cmd_and_args(line)
        if cmd == "QUIT":
            break
        if cmd is None:
            continue
        for out in engine.dispatch(cmd, args):
            print(out)
    return 0


if __name__ == "__main__":
    sys.exit(main())
