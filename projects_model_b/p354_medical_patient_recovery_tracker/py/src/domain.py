"""Domain entities, plan policy tables and recovery invariants."""

STATUS_ACTIVE = "active"
STATUS_HOLD = "on_hold"
STATUS_DISCHARGED = "discharged"
STATUSES = (STATUS_ACTIVE, STATUS_HOLD, STATUS_DISCHARGED)

KIND_MED = "med"
KIND_PT = "pt"
KIND_APPT = "appt"
KINDS = (KIND_MED, KIND_PT, KIND_APPT)
KIND_WEIGHT = {KIND_MED: 100, KIND_PT: 120, KIND_APPT: 105}

PLANS = ("basic", "plus", "intensive")
PLAN_TARGET = {"basic": 12000, "plus": 20000, "intensive": 32000}

BASELINE_MIN = 0
BASELINE_MAX = 800
POINTS_MIN = 0
POINTS_MAX = 200
SCORE_CAP = 1000
BPS_CAP = 10000
NAME_MAX = 24


class DomainError(Exception):
    """Raised when a domain invariant rejects the requested mutation."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


class Milestone:
    """One recorded recovery event with a stable per-patient sequence number."""

    __slots__ = ("seq", "kind", "points")

    def __init__(self, seq, kind, points):
        self.seq = seq
        self.kind = kind
        self.points = points

    def weighted(self):
        return self.points * KIND_WEIGHT[self.kind]

    def clone(self):
        return Milestone(self.seq, self.kind, self.points)


class Patient:
    """A registered patient plus its ordered milestone history."""

    __slots__ = ("pid", "name", "plan", "baseline", "status", "milestones")

    def __init__(self, pid, name, plan, baseline):
        self.pid = pid
        self.name = name
        self.plan = plan
        self.baseline = baseline
        self.status = STATUS_ACTIVE
        self.milestones = []

    def clone(self):
        copy = Patient(self.pid, self.name, self.plan, self.baseline)
        copy.status = self.status
        copy.milestones = [item.clone() for item in self.milestones]
        return copy

    def weighted_total(self):
        total = 0
        for item in self.milestones:
            total += item.weighted()
        return total

    def score(self):
        value = self.baseline + self.weighted_total() // 100
        return SCORE_CAP if value > SCORE_CAP else value

    def adherence_bps(self):
        value = self.weighted_total() * BPS_CAP // PLAN_TARGET[self.plan]
        return BPS_CAP if value > BPS_CAP else value

    def last_kind(self):
        return self.milestones[-1].kind if self.milestones else "none"

    def trend(self):
        count = len(self.milestones)
        if count == 0:
            return "none"
        if count == 1:
            return "rising" if self.milestones[0].points > 0 else "flat"
        last = self.milestones[-1].points
        prior = self.milestones[-2].points
        if last > prior:
            return "rising"
        return "flat" if last == prior else "falling"


def valid_name(text):
    """Names are short ASCII labels made of letters, digits, dash or underscore."""
    if not text or len(text) > NAME_MAX:
        return False
    for char in text:
        if not (char.isascii() and (char.isalnum() or char in "-_")):
            return False
    return True


def build_patient(pid, name, plan, baseline):
    """Construct a validated active patient or raise a domain error."""
    if not pid or len(pid) > 16 or not valid_name(pid):
        raise DomainError("ARG")
    if not valid_name(name):
        raise DomainError("ARG")
    if plan not in PLANS:
        raise DomainError("ARG")
    if baseline < BASELINE_MIN or baseline > BASELINE_MAX:
        raise DomainError("RANGE")
    return Patient(pid, name, plan, baseline)


def add_milestone(patient, kind, points):
    """Append a milestone, enforcing terminal-status lock and point bounds."""
    if patient.status == STATUS_DISCHARGED:
        raise DomainError("LOCKED")
    if kind not in KINDS or points < POINTS_MIN or points > POINTS_MAX:
        raise DomainError("ARG")
    item = Milestone(len(patient.milestones) + 1, kind, points)
    patient.milestones.append(item)
    return item


def change_status(patient, status):
    """Apply a status transition; discharged patients are immutable."""
    if patient.status == STATUS_DISCHARGED:
        raise DomainError("LOCKED")
    if status not in STATUSES:
        raise DomainError("ARG")
    if status == patient.status:
        raise DomainError("ARG")
    patient.status = status
    return patient
