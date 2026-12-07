"""Entity containers, key indexes and session state for the engine."""


class Athlete:
    """A registered athlete belonging to the session sport."""

    def __init__(self, ath_id, name, sport):
        self.ath_id = ath_id
        self.name = name
        self.sport = sport


class Record:
    """One performance record of goals/assists/minutes/shots for an athlete."""

    def __init__(self, rid, ath_id, goals, assists, minutes, shots):
        self.rid = rid
        self.ath_id = ath_id
        self.goals = goals
        self.assists = assists
        self.minutes = minutes
        self.shots = shots

    def metrics(self):
        return (self.goals, self.assists, self.minutes, self.shots)

    def assign(self, goals, assists, minutes, shots):
        self.goals = goals
        self.assists = assists
        self.minutes = minutes
        self.shots = shots


class Store:
    """Whole engine state: roster, records, insertion order and undo stack."""

    def __init__(self):
        self.reset("", 0)

    def reset(self, sport, capacity):
        self.sport = sport
        self.capacity = capacity
        self.initialized = len(sport) > 0
        self.athletes = {}
        self.records = {}
        self.order = []
        self.history = []

    def find_athlete(self, ath_id):
        return self.athletes.get(ath_id)

    def find_record(self, rid):
        return self.records.get(rid)

    def roster_size(self):
        return len(self.athletes)

    def record_size(self):
        return len(self.records)

    def attach_record(self, record):
        self.records[record.rid] = record
        self.order.append(record.rid)

    def detach_record(self, rid):
        if rid in self.records:
            del self.records[rid]
        if rid in self.order:
            self.order.remove(rid)

    def athlete_records(self, ath_id):
        """Records of one athlete in deterministic insertion order."""
        picked = []
        for rid in self.order:
            rec = self.records.get(rid)
            if rec is not None and rec.ath_id == ath_id:
                picked.append(rec)
        return picked

    def athletes_of_sport(self, sport):
        picked = []
        for ath_id in sorted(self.athletes.keys()):
            ath = self.athletes[ath_id]
            if ath.sport == sport:
                picked.append(ath)
        return picked
