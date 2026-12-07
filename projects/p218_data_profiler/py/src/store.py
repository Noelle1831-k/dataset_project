"""In-memory record store indexed by integer id."""

MAX_RECORDS = 4096


class Record:
    def __init__(self, rid, name, score, city):
        self.id = rid
        self.name = name
        self.score = score
        self.city = city

    def copy(self):
        return Record(self.id, self.name, self.score, self.city)

    def missing(self, field):
        if field == "name":
            return self.name == "_"
        if field == "city":
            return self.city == "_"
        return self.score < 0


class Store:
    def __init__(self):
        self.rows = {}

    def count(self):
        return len(self.rows)

    def get(self, rid):
        return self.rows.get(rid)

    def insert(self, record):
        if len(self.rows) >= MAX_RECORDS:
            return False
        self.rows[record.id] = record
        return True

    def remove(self, rid):
        return self.rows.pop(rid, None)

    def all(self):
        return [self.rows[key] for key in sorted(self.rows)]
