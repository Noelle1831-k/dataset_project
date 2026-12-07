"""Undo stack: records every accepted action and replays its inverse."""


class Timeline:
    def __init__(self):
        self.records = []

    def clear(self):
        self.records = []

    def push(self, record):
        if record is not None:
            self.records.append(record)

    def depth(self):
        return len(self.records)

    def undo(self, garage):
        if not self.records:
            return None
        record = self.records.pop()
        action = record["action"]
        cid = record.get("id")
        if action == "CAR":
            garage.remove(cid)
            garage.drop_races(cid)
        elif action == "UPGRADE":
            car = garage.get(cid)
            if car is not None:
                car.level = record["prev"]
        elif action == "RACE":
            garage.pop_race()
        elif action == "FEAT":
            car = garage.get(cid)
            if car is not None:
                car.power = record["power"]
                car.grip = record["grip"]
                car.slots = record["slots"]
        return action

    def summary(self):
        """Report the pending action histogram, used by state diagnostics."""
        buckets = {"CAR": 0, "UPGRADE": 0, "RACE": 0, "FEAT": 0}
        for record in self.records:
            key = record["action"]
            if key in buckets:
                buckets[key] += 1
        return buckets
