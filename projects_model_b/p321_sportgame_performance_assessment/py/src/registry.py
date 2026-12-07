"""Indexed athlete and match-record repository with snapshot support."""
from dataclasses import replace
from domain import Athlete, Record


class Registry:
    def __init__(self):
        self.athletes = {}
        self.records = {}
        self.next_rec = 1

    def clone(self):
        athletes = {key: replace(value) for key, value in self.athletes.items()}
        records = {key: replace(value) for key, value in self.records.items()}
        copy = Registry()
        copy.athletes = athletes
        copy.records = records
        copy.next_rec = self.next_rec
        return copy

    def restore(self, snapshot):
        self.athletes = {key: replace(value) for key, value in snapshot.athletes.items()}
        self.records = {key: replace(value) for key, value in snapshot.records.items()}
        self.next_rec = snapshot.next_rec

    def add_athlete(self, athlete):
        self.athletes[athlete.athlete] = athlete

    def get_athlete(self, athlete_id):
        return self.athletes.get(athlete_id)

    def next_record_id(self):
        rec = self.next_rec
        self.next_rec += 1
        return rec

    def add_record(self, record):
        self.records[record.rec] = record

    def get_record(self, rec_id):
        return self.records.get(rec_id)

    def remove_record(self, rec_id):
        return self.records.pop(rec_id, None)

    def match_exists(self, athlete_id, match):
        for record in self.records.values():
            if record.athlete == athlete_id and record.match == match:
                return True
        return False

    def records_for(self, athlete_id):
        return sorted((r for r in self.records.values() if r.athlete == athlete_id),
                      key=lambda record: record.rec)

    def aggregate(self, athlete_id):
        rows = self.records_for(athlete_id)
        total = {"games": len(rows), "goals": 0, "assists": 0, "minutes": 0,
                 "rating_sum": 0, "score": 0}
        for record in rows:
            total["goals"] += record.goals
            total["assists"] += record.assists
            total["minutes"] += record.minutes
            total["rating_sum"] += record.rating
            total["score"] += record.goals * 100 + record.assists * 60
            total["score"] += record.minutes + record.rating * 10
        if total["games"]:
            total["rating"] = total["rating_sum"] // total["games"]
        else:
            total["rating"] = 0
        return total

    def athlete_count(self):
        return len(self.athletes)

    def record_count(self):
        return len(self.records)
