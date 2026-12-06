"""Entity containers, lookups and state initialization for FitnessCoach."""

from parser import equip_index


class Exercise:
    def __init__(self, eid, name, muscle, equip, duration, intensity, cal):
        self.eid = eid
        self.name = name
        self.muscle = muscle
        self.equip = equip
        self.duration = duration
        self.intensity = intensity
        self.cal = cal

    def copy(self):
        return Exercise(self.eid, self.name, self.muscle, self.equip,
                        self.duration, self.intensity, self.cal)


class Session:
    def __init__(self, ex_id, muscle, minutes, calories):
        self.ex_id = ex_id
        self.muscle = muscle
        self.minutes = minutes
        self.calories = calories


class User:
    def __init__(self, uid):
        self.uid = uid
        self.goal = "strength"
        self.level = 1
        self.equip_mask = 0
        self.max_duration = 60
        self.total_min = 0
        self.total_cal = 0
        self.sessions = []


class State:
    def __init__(self):
        self.exercises = {}
        self.users = {}
        self.undo = []
        self.seq = 0


def find_ex(state, eid):
    return state.exercises.get(eid)


def find_user(state, uid):
    return state.users.get(uid)


def has_equip(user, equip):
    if equip == "none":
        return True
    slot = equip_index(equip)
    if slot < 0:
        return False
    return (user.equip_mask & (1 << slot)) != 0
