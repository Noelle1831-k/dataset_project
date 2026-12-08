"""Stateful planner operations: policy gates, mutation and reporting."""
from domain import FIELDS, MAX_TASKS, Task, can_move, is_status
from lexer import LexError, collect, decode_int, require, valid_id, valid_title
from metrics import report_lines
from search import filter_tasks, leaderboard


class Planner:
    """Owns the tick clock and dispatches every domain command."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal
        self.tick = 0

    def dispatch(self, cmd, pairs):
        """Route a decoded command to its handler, raising LexError on failure."""
        handler = {
            "ADD": self.op_add,
            "UPDATE": self.op_update,
            "MOVE": self.op_move,
            "REMOVE": self.op_remove,
            "TICK": self.op_tick,
            "FILTER": self.op_filter,
            "INSPECT": self.op_inspect,
            "LEADERBOARD": self.op_leaderboard,
            "REPORT": self.op_report,
            "ROLLBACK": self.op_rollback,
        }.get(cmd)
        if handler is None:
            raise LexError("UNKNOWN_CMD")
        return handler(pairs)

    def op_add(self, pairs):
        args = collect(pairs, ("id", "title", "prio", "est", "due"))
        require(args, ("id", "title", "prio", "est", "due"))
        tid = valid_id(args["id"])
        title = valid_title(args["title"])
        prio = decode_int(args["prio"], *FIELDS["prio"])
        est = decode_int(args["est"], *FIELDS["est"])
        due = decode_int(args["due"], *FIELDS["due"])
        if self.registry.get(tid) is not None:
            raise LexError("DUP_ID")
        if self.registry.size() >= MAX_TASKS:
            raise LexError("CAPACITY")
        self.journal.push(self.registry, self.tick)
        self.registry.add(Task(tid, title, prio, est, due))
        return ["OK ADD %s tick=%d" % (tid, self.tick)]

    def op_update(self, pairs):
        args = collect(pairs, ("id", "prio", "est", "due", "title"))
        require(args, ("id",))
        if not any(key in args for key in ("prio", "est", "due", "title")):
            raise LexError("MISSING_ARG")
        tid = valid_id(args["id"])
        task = self.registry.get(tid)
        if task is None:
            raise LexError("NOT_FOUND")
        staged = {}
        for key in ("prio", "est", "due"):
            if key in args:
                staged[key] = decode_int(args[key], *FIELDS[key])
        if "title" in args:
            staged["title"] = valid_title(args["title"])
        self.journal.push(self.registry, self.tick)
        for key, value in staged.items():
            setattr(task, key, value)
        task.rev += 1
        return ["OK UPDATE %s rev=%d" % (tid, task.rev)]

    def op_move(self, pairs):
        args = collect(pairs, ("id", "to"))
        require(args, ("id", "to"))
        tid = valid_id(args["id"])
        dst = args["to"].upper()
        if not is_status(dst):
            raise LexError("BAD_STATUS")
        task = self.registry.get(tid)
        if task is None:
            raise LexError("NOT_FOUND")
        if task.status == dst:
            raise LexError("SAME_STATUS")
        if not can_move(task.status, dst):
            raise LexError("BAD_TRANSITION")
        self.journal.push(self.registry, self.tick)
        task.status = dst
        task.rev += 1
        return ["OK MOVE %s %s" % (tid, dst)]

    def op_remove(self, pairs):
        args = collect(pairs, ("id",))
        require(args, ("id",))
        tid = valid_id(args["id"])
        if self.registry.get(tid) is None:
            raise LexError("NOT_FOUND")
        self.journal.push(self.registry, self.tick)
        self.registry.remove(tid)
        return ["OK REMOVE %s" % tid]

    def op_tick(self, pairs):
        args = collect(pairs, ("n",))
        require(args, ("n",))
        step = decode_int(args["n"], 1, 1000)
        self.tick += step
        late = 0
        for task in self.registry.tasks():
            if task.due <= self.tick and task.status != "DONE":
                late += 1
        return ["OK TICK tick=%d overdue=%d" % (self.tick, late)]

    def op_filter(self, pairs):
        args = collect(pairs, ("status", "prio_min", "due_max"))
        status = None
        if "status" in args:
            status = args["status"].upper()
            if not is_status(status):
                raise LexError("BAD_STATUS")
        prio_min = decode_int(args["prio_min"], 0, 10) if "prio_min" in args else None
        due_max = decode_int(args["due_max"], 0, 10000) if "due_max" in args else None
        rows = filter_tasks(self.registry.tasks(), status, prio_min, due_max)
        lines = ["COUNT %d" % len(rows)]
        for task in rows:
            lines.append("TASK %s %s prio=%d est=%d due=%d score=%d" % (
                task.tid, task.status, task.prio, task.est, task.due, task.score()))
        return lines

    def op_inspect(self, pairs):
        args = collect(pairs, ("id",))
        require(args, ("id",))
        tid = valid_id(args["id"])
        task = self.registry.get(tid)
        if task is None:
            raise LexError("NOT_FOUND")
        return ["TASK %s %s prio=%d est=%d due=%d score=%d rev=%d title=%s" % (
            task.tid, task.status, task.prio, task.est, task.due, task.score(),
            task.rev, task.title)]

    def op_leaderboard(self, pairs):
        args = collect(pairs, ("k",))
        require(args, ("k",))
        k = decode_int(args["k"], 1, 100)
        rows = leaderboard(self.registry.tasks(), k)
        lines = ["COUNT %d" % len(rows)]
        for rank, task in enumerate(rows, 1):
            lines.append("RANK %d %s score=%d" % (rank, task.tid, task.score()))
        return lines

    def op_report(self, pairs):
        collect(pairs, ())
        return report_lines(self.registry, self.tick)

    def op_rollback(self, pairs):
        args = collect(pairs, ("n",))
        require(args, ("n",))
        count = decode_int(args["n"], 1, 1000)
        restored, tick = self.journal.rollback(self.registry, count)
        if restored == 0:
            raise LexError("EMPTY_JOURNAL")
        self.tick = tick
        return ["OK ROLLBACK restored=%d tick=%d" % (restored, self.tick)]
