"""Entity containers, indexing and capacity limits for the tracker."""

MAX_EXERCISES = 128
MAX_HISTORY = 200


class Athlete:
    __slots__ = ("aid", "name", "sport", "age", "level", "plan_secs", "plan_value")

    def __init__(self, aid, name, sport, age, level):
        self.aid = aid
        self.name = name
        self.sport = sport
        self.age = age
        self.level = level
        self.plan_secs = 0
        self.plan_value = 0


class Exercise:
    __slots__ = ("eid", "name", "sport", "secs", "load")

    def __init__(self, eid, name, sport, secs, load):
        self.eid = eid
        self.name = name
        self.sport = sport
        self.secs = secs
        self.load = load


class Injury:
    __slots__ = ("iid", "aid", "kind", "severity", "days", "recovery")

    def __init__(self, iid, aid, kind, severity, days):
        self.iid = iid
        self.aid = aid
        self.kind = kind
        self.severity = severity
        self.days = days
        self.recovery = 0


class Store:
    def __init__(self):
        self.athletes = {}
        self.exercises = {}
        self.injuries = {}

    def athlete_count(self):
        return len(self.athletes)

    def exercise_count(self):
        return len(self.exercises)

    def injury_count(self):
        return len(self.injuries)

    def get_athlete(self, aid):
        return self.athletes.get(aid)

    def get_exercise(self, eid):
        return self.exercises.get(eid)

    def get_injury(self, iid):
        return self.injuries.get(iid)

    def add_athlete(self, athlete):
        if athlete.aid in self.athletes:
            return False
        self.athletes[athlete.aid] = athlete
        return True

    def add_exercise(self, exercise):
        if exercise.eid in self.exercises:
            return False
        if len(self.exercises) >= MAX_EXERCISES:
            return False
        self.exercises[exercise.eid] = exercise
        return True

    def add_injury(self, injury):
        if injury.iid in self.injuries:
            return False
        self.injuries[injury.iid] = injury
        return True

    def remove_athlete(self, aid):
        if aid in self.athletes:
            del self.athletes[aid]

    def remove_exercise(self, eid):
        if eid in self.exercises:
            del self.exercises[eid]

    def remove_injury(self, iid):
        if iid in self.injuries:
            del self.injuries[iid]

    def injuries_of(self, aid):
        """Collect this athlete's injuries in ascending id order."""
        selected = []
        for iid in self.injuries:
            record = self.injuries[iid]
            if record.aid == aid:
                selected.append(record)
        selected.sort(key=lambda item: item.iid)
        return selected

    def athletes_of(self, sport):
        selected = []
        for aid in self.athletes:
            athlete = self.athletes[aid]
            if athlete.sport == sport:
                selected.append(athlete)
        selected.sort(key=lambda item: item.aid)
        return selected

    def exercises_of(self, sport):
        selected = []
        for eid in self.exercises:
            exercise = self.exercises[eid]
            if exercise.sport == sport:
                selected.append(exercise)
        selected.sort(key=lambda item: item.eid)
        return selected
