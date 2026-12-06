"""Command router and stdin -> stdout execution loop."""

import sys

import analytics
import mutations
import parser
import query
import ranking
from history import History
from store import Store


class Engine:
    def __init__(self):
        self.store = Store()
        self.history = History()

    def emit(self, code, lines):
        if code is not None:
            print("ERR " + code)
            return
        for line in lines:
            print(line)

    def run(self, tokens):
        cmd = tokens[0]
        if cmd == "INIT":
            if len(tokens) != 2:
                return "SYNTAX", []
            budget = parser.parse_non_negative(tokens[1])
            if budget is None:
                return "ARG", []
            self.store.reset(budget)
            self.history.clear()
            return None, ["OK"]
        if cmd == "ADD_MEMBER":
            return self.cmd_add_member(tokens)
        if cmd == "ADD_TASK":
            return self.cmd_add_task(tokens)
        if cmd == "ASSIGN":
            return self.cmd_assign(tokens)
        if cmd == "START":
            return self.cmd_start(tokens)
        if cmd == "COMPLETE":
            return self.cmd_complete(tokens)
        if cmd == "UNDO":
            if len(tokens) != 1:
                return "SYNTAX", []
            return self.history.undo(self.store), ["OK"]
        if cmd == "QUERY":
            return query.dispatch(self.store, tokens[1:])
        if cmd == "RANK":
            if len(tokens) != 3:
                return "SYNTAX", []
            limit = parser.parse_non_negative(tokens[2])
            if limit is None:
                return "ARG", []
            return ranking.dispatch(self.store, [tokens[1], limit])
        if cmd == "STATS":
            if len(tokens) != 1:
                return "SYNTAX", []
            return analytics.stats(self.store)
        return "UNKNOWN", []

    def cmd_add_member(self, tokens):
        if len(tokens) != 4:
            return "SYNTAX", []
        ident = parser.parse_ident(tokens[1])
        skill = parser.parse_ident(tokens[2])
        rate = parser.parse_positive(tokens[3])
        if ident is None or skill is None or rate is None:
            return "ARG", []
        err = mutations.add_member(self.store, ident, skill, rate)
        if err is not None:
            return err, []
        self.history.record_add_member(ident)
        return None, ["OK " + ident]

    def cmd_add_task(self, tokens):
        if len(tokens) != 6:
            return "SYNTAX", []
        ident = parser.parse_ident(tokens[1])
        skill = parser.parse_ident(tokens[2])
        duration = parser.parse_positive(tokens[3])
        priority = parser.parse_priority(tokens[4])
        dep = tokens[5]
        if dep != "-":
            dep = parser.parse_ident(dep)
        if ident is None or skill is None or duration is None:
            return "ARG", []
        if priority is None or dep is None:
            return "ARG", []
        err = mutations.add_task(self.store, ident, skill, duration, priority, dep)
        if err is not None:
            return err, []
        self.history.record_add_task(ident)
        return None, ["OK " + ident]

    def cmd_assign(self, tokens):
        if len(tokens) != 3:
            return "SYNTAX", []
        task_id = parser.parse_ident(tokens[1])
        member_id = parser.parse_ident(tokens[2])
        if task_id is None or member_id is None:
            return "ARG", []
        err = mutations.assign(self.store, task_id, member_id)
        if err is not None:
            return err, []
        self.history.record_assign(task_id, member_id)
        return None, ["OK"]

    def cmd_start(self, tokens):
        if len(tokens) != 2:
            return "SYNTAX", []
        task_id = parser.parse_ident(tokens[1])
        if task_id is None:
            return "ARG", []
        err = mutations.start(self.store, task_id)
        if err is not None:
            return err, []
        task = self.store.tasks[task_id]
        self.history.record_start(task_id, task.member, task.cost, task.duration)
        return None, ["OK"]

    def cmd_complete(self, tokens):
        if len(tokens) != 2:
            return "SYNTAX", []
        task_id = parser.parse_ident(tokens[1])
        if task_id is None:
            return "ARG", []
        err = mutations.complete(self.store, task_id)
        if err is not None:
            return err, []
        task = self.store.tasks[task_id]
        self.history.record_complete(task_id, task.member)
        return None, ["OK"]


def main():
    engine = Engine()
    while True:
        line = sys.stdin.readline()
        if line == "":
            break
        tokens = parser.tokenize(line)
        if len(tokens) == 0:
            continue
        if tokens[0] == "QUIT":
            break
        code, lines = engine.run(tokens)
        engine.emit(code, lines)
    return 0


if __name__ == "__main__":
    sys.exit(main())
