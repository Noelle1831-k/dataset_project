"""Entity containers, capacity limits and suite bookkeeping."""

MAX_CASES = 300
MAX_SUITES = 50
DURATION_MAX = 100000


class Case(object):
    __slots__ = ("cid", "suite", "priority", "duration")

    def __init__(self, cid, suite, priority, duration):
        self.cid = cid
        self.suite = suite
        self.priority = priority
        self.duration = duration

    def score(self):
        return self.priority * 20000 + (DURATION_MAX - self.duration)

    def clone(self):
        return Case(self.cid, self.suite, self.priority, self.duration)


class Store(object):
    def __init__(self):
        self.suites = {}
        self.cases = {}
        self.suite_order = []

    def case_count(self):
        return len(self.cases)

    def suite_count(self):
        return len(self.suites)

    def has_suite(self, sid):
        return sid in self.suites

    def add_suite(self, sid, budget):
        if self.has_suite(sid):
            return "DUP"
        if len(self.suites) >= MAX_SUITES:
            return "LIMIT"
        self.suites[sid] = budget
        self.suite_order.append(sid)
        return None

    def add_case(self, case):
        if case.cid in self.cases:
            return "DUP"
        if len(self.cases) >= MAX_CASES:
            return "LIMIT"
        self.cases[case.cid] = case
        return None

    def suite_budget(self, sid):
        return self.suites.get(sid)

    def cases_for(self, sid):
        picked = []
        for cid in sorted(self.cases):
            holder = self.cases[cid]
            if holder.suite == sid:
                picked.append(holder)
        return picked

    def fold_durations(self, sid):
        total = 0
        for holder in self.cases.values():
            if holder.suite == sid:
                total += holder.duration
        return total

    def drop_suite(self, sid):
        victims = [holder.cid for holder in self.cases_for(sid)]
        for cid in victims:
            del self.cases[cid]
        if sid in self.suites:
            del self.suites[sid]
            if sid in self.suite_order:
                self.suite_order.remove(sid)
        return victims
