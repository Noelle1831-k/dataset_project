"""Entity containers, lookup helpers and capacity rules for tracked skills."""

STATUS_NAMES = ["active", "paused", "done"]
MAX_SKILLS = 1024
MAX_HISTORY = 1024


class Skill:
    def __init__(self, sid, name, category, difficulty, target):
        self.sid = sid
        self.name = name
        self.category = category
        self.difficulty = difficulty
        self.target = target
        self.total_reps = 0
        self.total_points = 0
        self.best = 0
        self.log_count = 0
        self.status = 0

    def clone(self):
        copy = Skill(self.sid, self.name, self.category, self.difficulty, self.target)
        copy.total_reps = self.total_reps
        copy.total_points = self.total_points
        copy.best = self.best
        copy.log_count = self.log_count
        copy.status = self.status
        return copy

    def status_name(self):
        if 0 <= self.status < len(STATUS_NAMES):
            return STATUS_NAMES[self.status]
        return STATUS_NAMES[0]


def progress_of(skill):
    if skill.target <= 0:
        return 0
    pct = (skill.total_points * 100) // skill.target
    if pct > 100:
        return 100
    return pct


def status_index(token):
    idx = 0
    while idx < len(STATUS_NAMES):
        if STATUS_NAMES[idx] == token:
            return idx
        idx += 1
    return -1


class Store:
    def __init__(self):
        self.skills = []
        self.history = []

    def count(self):
        return len(self.skills)

    def find_index(self, sid):
        idx = 0
        while idx < len(self.skills):
            if self.skills[idx].sid == sid:
                return idx
            idx += 1
        return -1

    def get(self, sid):
        idx = self.find_index(sid)
        if idx < 0:
            return None
        return self.skills[idx]

    def add(self, skill):
        if len(self.skills) >= MAX_SKILLS:
            return False
        self.skills.append(skill)
        return True

    def remove_at(self, idx):
        if idx < 0 or idx >= len(self.skills):
            return None
        removed = self.skills[idx]
        del self.skills[idx]
        return removed

    def sorted_by_id(self):
        return sorted(self.skills, key=lambda item: item.sid)
