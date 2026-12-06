"""Record containers, identifier lookup and capacity bookkeeping."""

from parser import fail, ID_MAX, ID_MIN

MAX_RECORDS = 512
MAX_HISTORY = 4096


def make_record(rid, rep, region, amount, units):
    return {
        "id": rid,
        "rep": rep,
        "region": region,
        "amount": amount,
        "units": units,
    }


class Store:
    def __init__(self):
        self.records = {}
        self.peak_size = 0

    def size(self):
        return len(self.records)

    def has(self, rid):
        return rid in self.records

    def get(self, rid):
        return self.records.get(rid)

    def require(self, rid):
        rec = self.records.get(rid)
        if rec is None:
            fail("NOENT")
        return rec

    def insert(self, rec):
        rid = rec["id"]
        if rid < ID_MIN or rid > ID_MAX:
            fail("RANGE")
        if rid in self.records:
            fail("DUP")
        if len(self.records) >= MAX_RECORDS:
            fail("LIMIT")
        self.records[rid] = rec
        if len(self.records) > self.peak_size:
            self.peak_size = len(self.records)
        return True

    def remove(self, rid):
        if rid not in self.records:
            fail("NOENT")
        rec = self.records.pop(rid)
        return rec

    def replace(self, rid, amount, units):
        rec = self.records.get(rid)
        if rec is None:
            fail("NOENT")
        rec["amount"] = amount
        rec["units"] = units
        return rec

    def ids_sorted(self):
        ids = list(self.records.keys())
        ids.sort()
        return ids

    def clone_record(self, rec):
        return make_record(rec["id"], rec["rep"], rec["region"], rec["amount"], rec["units"])
