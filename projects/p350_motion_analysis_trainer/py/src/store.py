"""Entity container, capacity guard and sport indexing for the trainer."""

from parser import MAX_RECORDS


class Record:
    """One analysed performance recording."""

    def __init__(self, rid, athlete, sport, score, frames):
        self.id = rid
        self.athlete = athlete
        self.sport = sport
        self.score = score
        self.frames = frames

    def fields(self):
        return (self.id, self.athlete, self.sport, self.score, self.frames)

    def clone(self):
        return Record(self.id, self.athlete, self.sport, self.score, self.frames)


class Store:
    """Id-indexed record map preserving deterministic id-ascending scans."""

    def __init__(self):
        self.records = {}
        self.capacity = MAX_RECORDS

    def reset(self):
        self.records = {}

    def size(self):
        return len(self.records)

    def get(self, rid):
        return self.records.get(rid)

    def contains(self, rid):
        return rid in self.records

    def insert(self, rec):
        if len(self.records) >= self.capacity:
            return False
        self.records[rec.id] = rec
        return True

    def remove(self, rid):
        return self.records.pop(rid, None)

    def all_records(self):
        keys = sorted(self.records.keys())
        out = []
        for key in keys:
            out.append(self.records[key])
        return out

    def by_sport(self, sport):
        out = []
        for rec in self.all_records():
            if rec.sport == sport:
                out.append(rec)
        return out
