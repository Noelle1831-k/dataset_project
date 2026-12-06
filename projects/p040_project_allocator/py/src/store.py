"""Core entity containers and state initialization."""

STATUS_PENDING = "PENDING"
STATUS_ACTIVE = "ACTIVE"
STATUS_DONE = "DONE"


class Member:
    def __init__(self, ident, skill, rate):
        self.ident = ident
        self.skill = skill
        self.rate = rate
        self.busy = False
        self.task = None
        self.completed = 0


class Task:
    def __init__(self, ident, skill, duration, priority, dep):
        self.ident = ident
        self.skill = skill
        self.duration = duration
        self.priority = priority
        self.dep = dep
        self.status = STATUS_PENDING
        self.member = None
        self.cost = 0


class Store:
    def __init__(self):
        self.budget = 0
        self.spent = 0
        self.day = 0
        self.members = {}
        self.member_order = []
        self.tasks = {}
        self.task_order = []

    def reset(self, budget):
        self.budget = budget
        self.spent = 0
        self.day = 0
        self.members = {}
        self.member_order = []
        self.tasks = {}
        self.task_order = []

    def remaining(self):
        return self.budget - self.spent

    def add_member(self, member):
        self.members[member.ident] = member
        self.member_order.append(member.ident)

    def add_task(self, task):
        self.tasks[task.ident] = task
        self.task_order.append(task.ident)

    def drop_member(self, ident):
        if ident in self.members:
            del self.members[ident]
        if ident in self.member_order:
            self.member_order.remove(ident)

    def drop_task(self, ident):
        if ident in self.tasks:
            del self.tasks[ident]
        if ident in self.task_order:
            self.task_order.remove(ident)

    def dep_done(self, task):
        if task.dep is None:
            return True
        parent = self.tasks.get(task.dep)
        return parent is not None and parent.status == STATUS_DONE

    def counts(self):
        total = len(self.task_order)
        done = 0
        active = 0
        pending = 0
        blocked = 0
        for ident in self.task_order:
            task = self.tasks[ident]
            if task.status == STATUS_DONE:
                done += 1
            elif task.status == STATUS_ACTIVE:
                active += 1
            else:
                pending += 1
                if not self.dep_done(task):
                    blocked += 1
        return total, done, active, pending, blocked
