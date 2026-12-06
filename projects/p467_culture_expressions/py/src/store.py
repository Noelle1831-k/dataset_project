"""In-memory record store with stable lookup and replacement helpers."""

CAPACITY = 200


class Record:
    def __init__(self, ident, culture, form, title, duration, rating):
        self.id = ident
        self.culture = culture
        self.form = form
        self.title = title
        self.duration = duration
        self.rating = rating

    def clone(self):
        return Record(
            self.id,
            self.culture,
            self.form,
            self.title,
            self.duration,
            self.rating,
        )


class Store:
    def __init__(self):
        self.records = []

    def count(self):
        return len(self.records)

    def find(self, ident):
        for record in self.records:
            if record.id == ident:
                return record
        return None

    def add(self, record):
        if self.count() >= CAPACITY:
            return False
        self.records.append(record)
        return True

    def remove(self, ident):
        for pos in range(len(self.records)):
            if self.records[pos].id == ident:
                del self.records[pos]
                return True
        return False

    def replace(self, record):
        for pos in range(len(self.records)):
            if self.records[pos].id == record.id:
                self.records[pos] = record
                return True
        return False
