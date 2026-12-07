"""In-memory entity store and the deterministic wellness score."""


class Record:
    def __init__(self, ident, date, steps, sleep, calories, stress):
        self.id = ident
        self.date = date
        self.steps = steps
        self.sleep = sleep
        self.calories = calories
        self.stress = stress

    def score(self):
        step_pts = min(self.steps, 10000) * 30 // 10000
        if self.sleep <= 480:
            sleep_pts = self.sleep * 30 // 480
        else:
            sleep_pts = 30 - (self.sleep - 480) * 30 // 480
            if sleep_pts < 0:
                sleep_pts = 0
        if self.calories <= 2000:
            cal_pts = self.calories * 20 // 2000
        else:
            cal_pts = 20 - (self.calories - 2000) * 20 // 2000
            if cal_pts < 0:
                cal_pts = 0
        stress_pts = (10 - self.stress) * 20 // 9
        return step_pts + sleep_pts + cal_pts + stress_pts

    def copy(self):
        return Record(self.id, self.date, self.steps, self.sleep,
                      self.calories, self.stress)


class State:
    def __init__(self):
        self.records = {}
        self.history = []

    def get(self, ident):
        return self.records.get(ident)

    def contains(self, ident):
        return ident in self.records

    def put(self, record):
        self.records[record.id] = record

    def remove(self, ident):
        if ident in self.records:
            del self.records[ident]
            return True
        return False

    def count(self):
        return len(self.records)

    def all_records(self):
        return list(self.records.values())
