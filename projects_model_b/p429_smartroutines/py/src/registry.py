"""Indexed in-memory repositories plus aggregate counters."""

from domain import DomainError


class Registry:
    """Owns every mutable table of the engine."""

    def __init__(self):
        self.exercises = {}
        self.profiles = {}
        self.routines = {}
        self.logs = []

    def exercise_count(self):
        return len(self.exercises)

    def log_count(self):
        return len(self.logs)

    def snapshot(self):
        """Shallow copies are safe because entity values are frozen."""
        return {
            "exercises": dict(self.exercises),
            "profiles": dict(self.profiles),
            "routines": dict(self.routines),
            "logs": list(self.logs),
        }

    def restore(self, state):
        """Rehydrate in place so the engine keeps one registry handle."""
        self.exercises = dict(state["exercises"])
        self.profiles = dict(state["profiles"])
        self.routines = dict(state["routines"])
        self.logs = list(state["logs"])

    def add_exercise(self, exercise):
        if exercise.ex_id in self.exercises:
            raise DomainError("DUP")
        self.exercises[exercise.ex_id] = exercise
        return self.exercise_count()

    def update_exercise(self, ex_id, minutes, intensity, equip):
        current = self.exercises.get(ex_id)
        if current is None:
            raise DomainError("NOTFOUND")
        self.exercises[ex_id] = type(current)(current.ex_id, current.name,
                                              current.muscle, minutes,
                                              intensity, equip)
        return self.exercises[ex_id]

    def put_profile(self, profile):
        self.profiles[profile.uid] = profile

    def get_profile(self, uid):
        profile = self.profiles.get(uid)
        if profile is None:
            raise DomainError("NOPROFILE")
        return profile

    def add_routine(self, routine):
        if routine.rid in self.routines:
            raise DomainError("DUP")
        self.routines[routine.rid] = routine

    def get_routine(self, rid):
        routine = self.routines.get(rid)
        if routine is None:
            raise DomainError("NOTFOUND")
        return routine

    def add_log(self, entry):
        self.logs.append(entry)

    def user_logs(self, uid):
        return [entry for entry in self.logs if entry.uid == uid]

    def user_routines(self, uid):
        return [r for r in self.routines.values() if r.uid == uid]

    def exercises_for(self, muscle, maxmin):
        picked = [ex for ex in self.exercises.values()
                  if ex.muscle == muscle and ex.minutes <= maxmin]
        picked.sort(key=lambda ex: (ex.minutes, ex.ex_id))
        return picked

    def totals_by_user(self):
        totals = {}
        for entry in self.logs:
            cell = totals.setdefault(entry.uid, [0, 0, 0])
            cell[0] += entry.score
            cell[1] += entry.minutes
            cell[2] += 1
        return totals
