"""In-memory symptom record store and lookup indexes."""


class Store:
    def __init__(self):
        self.records = []
        self.next_id = 1

    def find_id(self, record_id):
        for rec in self.records:
            if rec["id"] == record_id:
                return rec
        return None

    def find_pair(self, sym, day):
        for rec in self.records:
            if rec["sym"] == sym and rec["day"] == day:
                return rec
        return None

    def add(self, sym, day, severity, duration):
        rec = {
            "id": self.next_id,
            "sym": sym,
            "day": day,
            "severity": severity,
            "duration": duration,
        }
        self.next_id += 1
        self.records.append(rec)
        return dict(rec)

    def remove_id(self, record_id):
        for index in range(len(self.records)):
            if self.records[index]["id"] == record_id:
                del self.records[index]
                return True
        return False

    def replace(self, rec):
        for index in range(len(self.records)):
            if self.records[index]["id"] == rec["id"]:
                self.records[index] = dict(rec)
                return True
        return False

    def restore(self, rec):
        if self.find_pair(rec["sym"], rec["day"]) is not None:
            return False
        self.records.append(dict(rec))
        if rec["id"] >= self.next_id:
            self.next_id = rec["id"] + 1
        return True

    def sorted_records(self):
        return sorted(self.records, key=lambda rec: (rec["day"], rec["id"]))

    def matching(self, sym):
        if sym == "*":
            return list(self.records)
        return [dict(rec) for rec in self.records if rec["sym"] == sym]
