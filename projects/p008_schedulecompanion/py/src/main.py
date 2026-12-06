"""Command router and stdin-to-stdout execution loop."""

import sys

from parser import parse_line
from store import Store
from history import History
from mutations import do_add, do_set, do_del, do_alloc, do_progress
from query import do_query
from ranking import do_recommend
from analytics import do_stats, do_report


class Engine:
    def __init__(self):
        self.store = Store()
        self.history = History()
        self.lines = []

    def emit(self, text):
        self.lines.append(text)

    def handle(self, raw):
        tokens = parse_line(raw)
        if not tokens:
            return
        cmd = tokens[0]
        args = tokens[1:]
        if cmd == "ADD":
            do_add(self.store, self.history, args, self.emit)
        elif cmd == "SET":
            do_set(self.store, self.history, args, self.emit)
        elif cmd == "DEL":
            do_del(self.store, self.history, args, self.emit)
        elif cmd == "ALLOC":
            do_alloc(self.store, self.history, args, self.emit)
        elif cmd == "PROGRESS":
            do_progress(self.store, self.history, args, self.emit)
        elif cmd == "RECOMMEND":
            do_recommend(self.store, args, self.emit)
        elif cmd == "QUERY":
            do_query(self.store, args, self.emit)
        elif cmd == "STATS":
            do_stats(self.store, args, self.emit)
        elif cmd == "REPORT":
            do_report(self.store, args, self.emit)
        elif cmd == "UNDO":
            self.do_undo(args)
        else:
            self.emit("ERR UNKNOWN")

    def do_undo(self, args):
        if len(args) != 0:
            self.emit("ERR ARGS")
            return
        entry = self.history.pop()
        if entry is None:
            self.emit("ERR EMPTY")
            return
        op, snapshot = entry
        self.store.restore(snapshot)
        self.emit("UNDO {}".format(op))


def run_lines(lines):
    engine = Engine()
    for raw in lines:
        tokens = parse_line(raw)
        if not tokens:
            continue
        if tokens[0] == "QUIT" or tokens[0] == "EOF":
            break
        engine.handle(raw)
    return engine


def main():
    try:
        data = sys.stdin.read()
    except (OSError, ValueError):
        data = ""
    engine = run_lines(data.splitlines())
    for line in engine.lines:
        print(line)
    return 0


if __name__ == "__main__":
    sys.exit(main())
