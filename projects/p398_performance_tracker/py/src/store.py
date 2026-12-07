"""In-memory athlete records, capacity control, and metric access."""

from dataclasses import dataclass

from parser import TOTAL, SPEED, AGILITY, ACCURACY

CAPACITY = 500


@dataclass
class Athlete:
    """One immutable identity plus three mutable component measurements."""

    id: int
    name: str
    speed: int
    agility: int
    accuracy: int

    def total(self):
        return self.speed + self.agility + self.accuracy


def metric_value(athlete, metric):
    """Read a component metric or the exact composite total."""
    if metric == SPEED:
        return athlete.speed
    if metric == AGILITY:
        return athlete.agility
    if metric == ACCURACY:
        return athlete.accuracy
    return athlete.total()


def metric_field(metric):
    """Map a component index to its dataclass field name."""
    fields = ("speed", "agility", "accuracy")
    return fields[metric]


class Store:
    """Dictionary-backed lookup with explicit capacity and sorted snapshots."""

    def __init__(self):
        self.records = {}

    def count(self):
        return len(self.records)

    def get(self, athlete_id):
        return self.records.get(athlete_id)

    def add(self, athlete):
        if athlete.id in self.records or len(self.records) >= CAPACITY:
            return False
        self.records[athlete.id] = athlete
        return True

    def remove(self, athlete_id):
        if athlete_id not in self.records:
            return None
        return self.records.pop(athlete_id)

    def restore(self, athlete):
        if athlete.id in self.records:
            return False
        self.records[athlete.id] = athlete
        return True

    def set_metric(self, athlete_id, metric, value):
        athlete = self.records.get(athlete_id)
        if athlete is None:
            return None
        setattr(athlete, metric_field(metric), value)
        return athlete

    def all_records(self):
        return [self.records[key] for key in sorted(self.records)]
