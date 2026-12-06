"""Stateful engine: task store, undo history and command dispatch."""

from models import Task, STATUSES, is_status, fmt2, parse_int, check_range
from algo import (greedy_allocate, recommend_key, recommend_score, load_buckets,
                  busiest, in_window, query_key, averages)

UNDO_LIMIT = 100
FIELDS = ["title", "priority", "duration", "slot", "progress"]


class Engine:
    def __init__(self):
        self.tasks = {}
        self.history = []
        self.op_count = 0

    def out(self, text):
        print(text)

    def snapshot(self):
        snap = {}
        for tid, task in self.tasks.items():
            snap[tid] = task.clone()
        return snap

    def push_undo(self, op, snap):
        self.history.append((op, snap))
        if len(self.history) > UNDO_LIMIT:
            self.history = self.history[-UNDO_LIMIT:]

    def sorted_tasks(self):
        return [self.tasks[k] for k in sorted(self.tasks.keys())]

    def handle(self, line):
        tokens = line.split()
        if not tokens:
            return
        cmd = tokens[0]
        args = tokens[1:]
        self.op_count += 1
        if cmd == "ADD":
            self.do_add(args)
        elif cmd == "SET":
            self.do_set(args)
        elif cmd == "DEL":
            self.do_del(args)
        elif cmd == "ALLOC":
            self.do_alloc(args)
        elif cmd == "PROGRESS":
            self.do_progress(args)
        elif cmd == "RECOMMEND":
            self.do_recommend(args)
        elif cmd == "QUERY":
            self.do_query(args)
        elif cmd == "STATS":
            self.do_stats(args)
        elif cmd == "REPORT":
            self.do_report(args)
        elif cmd == "UNDO":
            self.do_undo(args)
        else:
            self.out("ERR UNKNOWN")

    def parse_task_fields(self, p_tok, d_tok):
        p = parse_int(p_tok)
        d = parse_int(d_tok)
        if p is None or d is None:
            return None, None, "BAD_INT"
        if not check_range(p, 0, 10) or not check_range(d, 1, 480):
            return None, None, "RANGE"
        return p, d, None

    def do_add(self, args):
        if len(args) != 4:
            self.out("ERR ARGS")
            return
        tid = parse_int(args[0])
        if tid is None or tid <= 0:
            self.out("ERR BAD_ID")
            return
        title = args[1]
        if tid in self.tasks:
            self.out("ERR DUP_ID")
            return
        p, d, err = self.parse_task_fields(args[2], args[3])
        if err is not None:
            self.out("ERR " + err)
            return
        if not title:
            self.out("ERR BAD_TITLE")
            return
        self.push_undo("ADD", self.snapshot())
        self.tasks[tid] = Task(tid, title, p, d)
        self.out("OK ADD {} {} {}".format(tid, p, d))

    def do_set(self, args):
        if len(args) != 3:
            self.out("ERR ARGS")
            return
        tid = parse_int(args[0])
        if tid is None or tid <= 0:
            self.out("ERR BAD_ID")
            return
        field = args[1]
        if field not in FIELDS:
            self.out("ERR FIELD")
            return
        if tid not in self.tasks:
            self.out("ERR NO_ID")
            return
        task = self.tasks[tid]
        value = args[2]
        if field == "title":
            self.push_undo("SET", self.snapshot())
            task.title = value
            self.out("OK SET {} title {}".format(tid, value))
            return
        num = parse_int(value)
        if num is None:
            self.out("ERR BAD_INT")
            return
        valid = {
            "priority": (0, 10),
            "duration": (1, 480),
            "slot": (0, 1440),
            "progress": (0, 100),
        }
        lo, hi = valid[field]
        if not check_range(num, lo, hi):
            self.out("ERR RANGE")
            return
        if field == "slot" and num > 0:
            num = self.free_slot(task, num)
        self.push_undo("SET", self.snapshot())
        if field == "priority":
            task.priority = num
        elif field == "duration":
            task.duration = num
        elif field == "slot":
            task.slot = num
        else:
            task.progress = num
        self.out("OK SET {} {} {}".format(tid, field, num))

    def free_slot(self, task, start):
        for other in self.tasks.values():
            if other.tid == task.tid or other.slot <= 0:
                continue
            if start < other.end() and other.slot < start + task.duration:
                return start + 1
        return start

    def do_del(self, args):
        if len(args) != 1:
            self.out("ERR ARGS")
            return
        tid = parse_int(args[0])
        if tid is None or tid <= 0:
            self.out("ERR BAD_ID")
            return
        if tid not in self.tasks:
            self.out("ERR NO_ID")
            return
        self.push_undo("DEL", self.snapshot())
        del self.tasks[tid]
        self.out("OK DEL {}".format(tid))

    def do_alloc(self, args):
        if len(args) != 0:
            self.out("ERR ARGS")
            return
        self.push_undo("ALLOC", self.snapshot())
        intervals = []
        for task in self.sorted_tasks():
            if task.slot > 0:
                intervals.append((task.slot, task.end()))
        pending = [t for t in self.sorted_tasks() if t.slot == 0]
        assigned, last_end = greedy_allocate(pending, intervals)
        for task in sorted(assigned, key=lambda t: t.tid):
            self.out("ALLOC {} {} {}".format(task.tid, task.slot, task.end()))
        self.out("ALLOC_DONE {} {}".format(len(assigned), last_end))

    def do_progress(self, args):
        if len(args) != 2:
            self.out("ERR ARGS")
            return
        tid = parse_int(args[0])
        delta = parse_int(args[1])
        if tid is None or delta is None:
            self.out("ERR BAD_INT")
            return
        if tid <= 0:
            self.out("ERR BAD_ID")
            return
        if tid not in self.tasks:
            self.out("ERR NO_ID")
            return
        task = self.tasks[tid]
        self.push_undo("PROGRESS", self.snapshot())
        value = task.progress + delta
        if value > 100:
            value = 100
        elif value < 0:
            value = 0
        task.progress = value
        self.out("PROGRESS {} {} {}".format(tid, value, task.status()))

    def do_recommend(self, args):
        if len(args) != 1:
            self.out("ERR ARGS")
            return
        k = parse_int(args[0])
        if k is None or k < 0:
            self.out("ERR BAD_INT")
            return
        ordered = sorted(self.sorted_tasks(), key=recommend_key)
        picked = ordered[:k] if k < len(ordered) else ordered
        self.out("RECOMMEND {}".format(len(picked)))
        rank = 0
        for task in picked:
            rank += 1
            self.out("REC {} {} {} {}".format(rank, task.tid, recommend_score(task), task.title))

    def do_query(self, args):
        if len(args) != 3:
            self.out("ERR ARGS")
            return
        status = args[0]
        lo = parse_int(args[1])
        hi = parse_int(args[2])
        if lo is None or hi is None:
            self.out("ERR BAD_INT")
            return
        if not is_status(status):
            self.out("ERR STATUS")
            return
        matches = []
        for task in self.tasks.values():
            if task.status() == status and in_window(task.progress, lo, hi):
                matches.append(task)
        matches.sort(key=query_key)
        self.out("QUERY {}".format(len(matches)))
        for task in matches:
            self.out("Q {} {} {} {}".format(task.tid, task.priority, task.progress, task.title))

    def do_stats(self, args):
        if len(args) != 0:
            self.out("ERR ARGS")
            return
        tasks = self.sorted_tasks()
        total_p = 0
        total_g = 0
        total_d = 0
        allocated = 0
        counts = {"plan": 0, "active": 0, "progressing": 0, "done": 0}
        for task in tasks:
            total_p += task.priority
            total_g += task.progress
            total_d += task.duration
            counts[task.status()] += 1
            if task.slot > 0:
                allocated += 1
        n = len(tasks)
        avg_p = averages(total_p, n)
        avg_g = averages(total_g, n)
        self.out("STATS {} {} {} {} {}".format(n, fmt2(avg_p), fmt2(avg_g), total_d, allocated))
        self.out("S plan={} active={} progressing={} done={}".format(
            counts["plan"], counts["active"], counts["progressing"], counts["done"]))

    def do_report(self, args):
        if len(args) != 0:
            self.out("ERR ARGS")
            return
        counts = load_buckets(self.sorted_tasks())
        self.out("REPORT {}".format(len(counts)))
        for i in range(len(counts)):
            self.out("LOAD {} {}".format(i * 120, counts[i]))
        minute, best = busiest(counts)
        self.out("BUSIEST {} {}".format(minute, best))

    def do_undo(self, args):
        if len(args) != 0:
            self.out("ERR ARGS")
            return
        if not self.history:
            self.out("ERR EMPTY")
            return
        op, snap = self.history.pop()
        self.tasks = snap
        self.out("UNDO {}".format(op))


def run_lines(lines, engine=None):
    if engine is None:
        engine = Engine()
    for raw in lines:
        line = raw.strip()
        if not line:
            continue
        word = line.split()[0]
        if word == "QUIT" or word == "EOF":
            break
        engine.handle(line)
    return engine
