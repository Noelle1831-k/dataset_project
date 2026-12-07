"""Stateful command operations and allocation policy."""
from domain import build_project, build_role, build_task, valid_status
from journal import JournalLog
from lexer import collect_args, parse_int, require, valid_name
from metrics import build_report
from registry import Registry
from search import filter_tasks, render_task


class OperationEngine:
    """Coordinates the registry, allocation policy and snapshot journal."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()

    def init(self, tokens):
        args = collect_args(tokens, {"budget", "deadline"})
        if args is None or require(args, ("budget", "deadline")):
            return ["ERR INIT ARG"]
        budget = parse_int(args["budget"], 1, 1000000000)
        deadline = parse_int(args["deadline"], 1, 1000)
        if budget is None or deadline is None:
            return ["ERR INIT ARG"]
        if self.registry.has_project():
            return ["ERR INIT EXISTS"]
        self.journal.capture(self.registry.state)
        self.registry.reset(build_project(budget, deadline))
        return ["OK INIT budget=%d deadline=%d" % (budget, deadline)]

    def role(self, tokens):
        args = collect_args(tokens, {"name", "skill", "rate"})
        if args is None or require(args, ("name", "skill", "rate")):
            return ["ERR ROLE ARG"]
        name = args["name"]
        skill = parse_int(args["skill"], 1, 20)
        rate = parse_int(args["rate"], 0, 100)
        if not valid_name(name) or skill is None or rate is None:
            return ["ERR ROLE ARG"]
        if not self.registry.has_project():
            return ["ERR ROLE INIT"]
        if self.registry.role(name) is not None:
            return ["ERR ROLE EXISTS"]
        self.journal.capture(self.registry.state)
        self.registry.add_role(build_role(name, skill, rate))
        return ["OK ROLE name=%s skill=%d rate=%d" % (name, skill, rate)]

    def assign(self, tokens):
        keys = {"id", "role", "effort", "priority", "dep"}
        args = collect_args(tokens, keys)
        if args is None or require(args, ("id", "role", "effort", "priority")):
            return ["ERR ASSIGN ARG"]
        tid = args["id"]
        role_name = args["role"]
        effort = parse_int(args["effort"], 1, 1000)
        priority = parse_int(args["priority"], 1, 5)
        dep = args.get("dep", "-")
        if (not valid_name(tid) or not valid_name(role_name) or
                effort is None or priority is None):
            return ["ERR ASSIGN ARG"]
        if not self.registry.has_project():
            return ["ERR ASSIGN INIT"]
        if self.registry.task(tid) is not None:
            return ["ERR ASSIGN ID"]
        if self.registry.role(role_name) is None:
            return ["ERR ASSIGN ROLE"]
        if dep != "-":
            if not valid_name(dep) or dep == tid or self.registry.task(dep) is None:
                return ["ERR ASSIGN DEP"]
        else:
            dep = ""
        self.journal.capture(self.registry.state)
        self.registry.add_task(build_task(tid, role_name, effort, priority, dep))
        shown = dep if dep else "-"
        return ["OK ASSIGN id=%s role=%s effort=%d priority=%d dep=%s" %
                (tid, role_name, effort, priority, shown)]

    def advance(self, tokens):
        args = collect_args(tokens, {"ticks"})
        if args is None or require(args, ("ticks",)):
            return ["ERR ADVANCE ARG"]
        ticks = parse_int(args["ticks"], 1, 100)
        if ticks is None:
            return ["ERR ADVANCE ARG"]
        if not self.registry.has_project():
            return ["ERR ADVANCE INIT"]
        self.journal.capture(self.registry.state)
        state = self.registry.state
        for offset in range(ticks):
            self._run_tick(state, state.project.elapsed + 1)
            state.project.elapsed += 1
        counts = self.registry.counts()
        project = state.project
        return ["OK ADVANCE elapsed=%d/%d spent=%d/%d done=%d/%d" %
                (project.elapsed, project.deadline, project.spent,
                 project.budget, counts["done"], counts["total"])]

    def _run_tick(self, state, tick_number):
        used = {name: 0 for name in state.roles}
        eligible = []
        for task in state.tasks.values():
            if not task.done and (task.dep == "" or state.tasks[task.dep].done):
                eligible.append(task)
        eligible.sort(key=lambda task: (-task.priority, task.tid))
        for task in eligible:
            role = state.roles[task.role]
            available = role.skill - used[role.name]
            if available <= 0:
                continue
            if role.rate > 0:
                affordable = (state.project.budget - state.project.spent) // role.rate
            else:
                affordable = task.remaining
            units = min(available, task.remaining, max(0, affordable))
            if units <= 0:
                continue
            task.remaining -= units
            used[role.name] += units
            role.worked += units
            state.project.spent += units * role.rate
            if task.remaining == 0:
                task.done = True
                task.done_at = tick_number

    def undo(self, tokens):
        args = collect_args(tokens, {"steps"})
        if args is None:
            return ["ERR UNDO ARG"]
        steps = 1
        if "steps" in args:
            steps = parse_int(args["steps"], 1, 1000)
            if steps is None:
                return ["ERR UNDO ARG"]
        if self.journal.depth() == 0:
            return ["ERR UNDO EMPTY"]
        if not self.journal.can_restore(steps):
            return ["ERR UNDO RANGE"]
        restored = self.journal.restore(steps)
        self.registry.replace(restored)
        elapsed = restored.project.elapsed if restored.project else 0
        return ["OK UNDO steps=%d elapsed=%d" % (steps, elapsed)]

    def filter(self, tokens):
        allowed = {"status", "role", "id", "min_priority", "effort_min",
                   "effort_max", "sort"}
        args = collect_args(tokens, allowed)
        if args is None:
            return ["ERR FILTER ARG"]
        status = args.get("status", "all")
        if not valid_status(status):
            return ["ERR FILTER ARG"]
        role_name = args.get("role", "")
        tid = args.get("id", "")
        min_priority = _optional_int(args, "min_priority", 1, 5)
        effort_min = _optional_int(args, "effort_min", 0, 1000)
        effort_max = _optional_int(args, "effort_max", 0, 1000)
        if None in (min_priority, effort_min, effort_max):
            return ["ERR FILTER ARG"]
        if effort_min > effort_max:
            return ["ERR FILTER ARG"]
        if role_name and not valid_name(role_name):
            return ["ERR FILTER ARG"]
        if tid and not valid_name(tid):
            return ["ERR FILTER ARG"]
        if not self.registry.has_project():
            return ["ERR FILTER INIT"]
        sort_key = args.get("sort", "priority")
        if sort_key not in ("priority", "id", "remaining", "status"):
            return ["ERR FILTER ARG"]
        found = filter_tasks(self.registry.state, status, role_name, tid,
                             min_priority, effort_min, effort_max, sort_key)
        lines = ["OK FILTER count=%d" % len(found)]
        for task in found:
            lines.append(render_task(self.registry.state, task))
        lines.append("END")
        return lines

    def report(self, tokens):
        if collect_args(tokens, set()) is None:
            return ["ERR REPORT ARG"]
        if not self.registry.has_project():
            return ["ERR REPORT INIT"]
        return build_report(self.registry.state)


def _optional_int(args, key, low, high):
    if key not in args:
        return low
    return parse_int(args[key], low, high)
