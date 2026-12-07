"""Quest entities, status constants, builders and invariant checks."""

STATUS_ACTIVE = 0
STATUS_READY = 1
STATUS_COMPLETED = 2
STATUS_NAMES = ("ACTIVE", "READY", "COMPLETED")
MAX_OBJECTIVES = 4
MAX_REWARD = 100000
MAX_TARGET = 1000


class DomainError(Exception):
    def __init__(self, code):
        super().__init__(code)
        self.code = code


class Quest:
    __slots__ = ("quest_id", "reward", "targets", "progress", "status")

    def __init__(self, quest_id, reward, targets):
        self.quest_id = quest_id
        self.reward = reward
        self.targets = list(targets)
        self.progress = [0] * len(targets)
        self.status = STATUS_ACTIVE

    def total_target(self):
        return sum(self.targets)

    def total_progress(self):
        return sum(self.progress)

    def percent_bps(self):
        denominator = self.total_target()
        if denominator <= 0:
            return 0
        return (self.total_progress() * 10000) // denominator

    def all_objectives_done(self):
        for index, target in enumerate(self.targets):
            if self.progress[index] < target:
                return False
        return True

    def refresh_status(self):
        if self.status == STATUS_COMPLETED:
            return self.status
        self.status = STATUS_READY if self.all_objectives_done() else STATUS_ACTIVE
        return self.status

    def snapshot_row(self):
        return "id=%s status=%s reward=%d progress=%d percent=%d" % (
            self.quest_id, status_name(self.status), self.reward,
            self.total_progress(), self.percent_bps())


def status_name(status):
    if 0 <= status < len(STATUS_NAMES):
        return STATUS_NAMES[status]
    return "UNKNOWN"


def status_value(name):
    for index, label in enumerate(STATUS_NAMES):
        if label == name:
            return index
    raise DomainError("ARG")


def build_quest(quest_id, reward, targets):
    if not quest_id or len(targets) < 1 or len(targets) > MAX_OBJECTIVES:
        raise DomainError("ARG")
    if reward < 0 or reward > MAX_REWARD:
        raise DomainError("ARG")
    for target in targets:
        if target < 1 or target > MAX_TARGET:
            raise DomainError("ARG")
    return Quest(quest_id, reward, targets)


def validate_progress(quest, objective_index, amount):
    if quest.status != STATUS_ACTIVE:
        raise DomainError("STATE")
    if objective_index < 0 or objective_index >= len(quest.targets):
        raise DomainError("ARG")
    if amount < 1 or amount > 1000:
        raise DomainError("ARG")
    if quest.progress[objective_index] >= quest.targets[objective_index]:
        raise DomainError("STATE")
    return min(amount, quest.targets[objective_index] - quest.progress[objective_index])
