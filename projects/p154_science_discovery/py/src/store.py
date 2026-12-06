"""Core entity containers, id indexing and capacity management."""

MAX_EXP = 256
MAX_TRIALS = 4096
MAX_HISTORY = 8192

STATE_CODES = {"OPEN": 0, "LOCKED": 1, "ARCHIVED": 2}
STATE_NAMES = ["OPEN", "LOCKED", "ARCHIVED"]


class Experiment:
    def __init__(self, eid, field, budget, difficulty):
        self.eid = eid
        self.field = field
        self.budget = budget
        self.difficulty = difficulty
        self.spent = 0
        self.trial_count = 0
        self.yield_sum = 0
        self.state = 0
        self.alive = True

    def state_name(self):
        return STATE_NAMES[self.state]


class Trial:
    def __init__(self, tid, eid, cost, score):
        self.tid = tid
        self.eid = eid
        self.cost = cost
        self.score = score
        self.alive = True


class Store:
    def __init__(self):
        self.reset()

    def reset(self):
        self.exps = []
        self.trials = []
        self.exp_by_id = {}
        self.trial_by_id = {}
        self.exp_seq = 0

    def exp_count(self):
        return len(self.exps)

    def trial_count(self):
        return len(self.trials)

    def add_exp(self, eid, field, budget, difficulty):
        if eid in self.exp_by_id:
            return "DUP_ID"
        if len(self.exps) >= MAX_EXP:
            return "CAPACITY"
        e = Experiment(eid, field, budget, difficulty)
        self.exp_seq += 1
        self.exps.append(e)
        self.exp_by_id[eid] = e
        return None

    def get_exp(self, eid):
        return self.exp_by_id.get(eid)

    def add_trial(self, tid, eid, cost, score):
        if tid in self.trial_by_id:
            return "DUP_ID"
        if len(self.trials) >= MAX_TRIALS:
            return "CAPACITY"
        e = self.exp_by_id.get(eid)
        if e is None:
            return "NO_EXP"
        if e.state != 0:
            return "STATE"
        if e.spent + cost > e.budget:
            return "OVER_BUDGET"
        t = Trial(tid, eid, cost, score)
        self.trials.append(t)
        self.trial_by_id[tid] = t
        e.trial_count += 1
        e.spent += cost
        e.yield_sum += score
        return None

    def remove_exp(self, eid):
        e = self.exp_by_id.get(eid)
        if e is None or not e.alive:
            return False
        for t in self.trials:
            if t.alive and t.eid == eid:
                t.alive = False
                del self.trial_by_id[t.tid]
        e.alive = False
        del self.exp_by_id[eid]
        return True

    def remove_trial(self, tid):
        t = self.trial_by_id.get(tid)
        if t is None or not t.alive:
            return False
        e = self.exp_by_id.get(t.eid)
        if e is not None:
            e.trial_count -= 1
            e.spent -= t.cost
            e.yield_sum -= t.score
        t.alive = False
        del self.trial_by_id[tid]
        return True

    def live_exps(self):
        return [e for e in self.exps if e.alive]

    def live_trials(self):
        return [t for t in self.trials if t.alive]
