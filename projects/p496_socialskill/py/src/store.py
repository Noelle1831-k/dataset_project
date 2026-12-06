"""Entity containers and incremental aggregates for SocialSkill."""

SKILL_COUNT = 4


def new_skill_slot():
    return {"attempts": 0, "points": 0, "score_sum": 0}


class User:
    def __init__(self, uid, level):
        self.uid = uid
        self.level = level
        self.attempts = 0
        self.points = 0
        self.score_sum = 0
        self.best = 0
        self.goal = 0
        self.skills = [new_skill_slot() for _ in range(SKILL_COUNT)]


class Exercise:
    def __init__(self, eid, skill, difficulty):
        self.eid = eid
        self.skill = skill
        self.difficulty = difficulty
        self.base = difficulty * 10


class LogRecord:
    def __init__(self, uid, eid, skill, score, awarded):
        self.uid = uid
        self.eid = eid
        self.skill = skill
        self.score = score
        self.awarded = awarded


class State:
    def __init__(self):
        self.users = []
        self.exercises = []
        self.logs = []

    def find_user(self, uid):
        for user in self.users:
            if user.uid == uid:
                return user
        return None

    def find_exercise(self, eid):
        for ex in self.exercises:
            if ex.eid == eid:
                return ex
        return None

    def add_user(self, uid, level):
        user = User(uid, level)
        self.users.append(user)
        return user

    def add_exercise(self, eid, skill, difficulty):
        ex = Exercise(eid, skill, difficulty)
        self.exercises.append(ex)
        return ex

    def drop_last_user(self):
        if len(self.users) == 0:
            return None
        return self.users.pop()

    def drop_last_exercise(self):
        if len(self.exercises) == 0:
            return None
        return self.exercises.pop()

    def append_log(self, record):
        self.logs.append(record)

    def drop_last_log(self):
        if len(self.logs) == 0:
            return None
        return self.logs.pop()

    def recompute_best(self, uid):
        best = 0
        for rec in self.logs:
            if rec.uid == uid and rec.score > best:
                best = rec.score
        return best

    def total_points(self):
        total = 0
        for user in self.users:
            total += user.points
        return total
