"""Entity containers, id indexing and eligibility rules for exercises."""

from parser import LEVEL_CAP


class Exercise:
    """Immutable-by-convention record for one exercise library entry."""

    __slots__ = ("exid", "name", "muscle", "equip", "intensity", "minutes", "sets", "cal")

    def __init__(self, exid, name, muscle, equip, intensity, minutes, sets, cal):
        self.exid = exid
        self.name = name
        self.muscle = muscle
        self.equip = equip
        self.intensity = intensity
        self.minutes = minutes
        self.sets = sets
        self.cal = cal

    def snapshot(self):
        """Plain field copy used by the undo stack."""
        return {
            "exid": self.exid,
            "name": self.name,
            "muscle": self.muscle,
            "equip": self.equip,
            "intensity": self.intensity,
            "minutes": self.minutes,
            "sets": self.sets,
            "cal": self.cal,
        }


class Log:
    """One completed session record: day index, exercise and burn."""

    __slots__ = ("day", "exid", "minutes", "kcal")

    def __init__(self, day, exid, minutes, kcal):
        self.day = day
        self.exid = exid
        self.minutes = minutes
        self.kcal = kcal


class Store:
    """All mutable engine state: library, session log, goal and undo stack."""

    def __init__(self):
        self.exercises = {}
        self.logs = []
        self.history = []
        self.goal = None
        self.level = 0
        self.equip = 0

    def add(self, ex):
        """Insert an exercise; caller has already checked for duplicates."""
        self.exercises[ex.exid] = ex
        return True

    def get(self, exid):
        """Lookup that tolerates unknown ids by returning None."""
        return self.exercises.get(exid)

    def remove(self, exid):
        """Drop an exercise, keeping its historical session rows intact."""
        if exid in self.exercises:
            del self.exercises[exid]
            return True
        return False

    def sorted_ids(self):
        """Ascending id order is the canonical stable listing order."""
        return sorted(self.exercises.keys())

    def set_goal(self, goal, level, equip):
        """Replace the profile; previous values live in the undo record."""
        self.goal = goal
        self.level = level
        self.equip = equip

    def intensity_cap(self):
        """Highest intensity the current fitness level may attempt."""
        if self.level == 0:
            return 5
        return LEVEL_CAP.get(self.level, 5)

    def eligible(self):
        """Exercises matching equipment availability and level intensity cap."""
        cap = self.intensity_cap()
        picked = []
        for exid in self.sorted_ids():
            ex = self.exercises[exid]
            if ex.intensity > cap:
                continue
            if ex.equip != 0 and ex.equip != self.equip:
                continue
            picked.append(ex)
        return picked
