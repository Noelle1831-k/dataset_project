"""Entity container: patient records keyed by id, plus schema constants."""

from parser import valid_plan

FIELDS = ("id", "name", "age", "plan", "adh", "phy", "fol")
LOW_AGE = 0
HIGH_AGE = 130
LOW_BP = 0
HIGH_BP = 10000
TIER_CUTS = ((9000, "A"), (7500, "B"), (6000, "C"))


def make_patient(pid, name, age, plan, adh, phy, fol):
    """Build a fresh patient record dict with all trackable fields."""
    record = {
        "id": pid,
        "name": name,
        "age": age,
        "plan": plan,
        "adh": adh,
        "phy": phy,
        "fol": fol,
    }
    return record


def score_of(record):
    """Weighted recovery score in basis points, integer floor division."""
    adh = record["adh"]
    phy = record["phy"]
    fol = record["fol"]
    total = adh * 4 + phy * 3 + fol * 3
    return total // 10


def tier_of(score):
    """Map a score onto a letter tier with ordered threshold checks."""
    for cut, letter in TIER_CUTS:
        if score >= cut:
            return letter
    return "D"


class Store:
    """Id-indexed map plus the ordered id list used for deterministic scans."""

    def __init__(self):
        self.by_id = {}
        self.order = []

    def size(self):
        return len(self.order)

    def has(self, pid):
        return pid in self.by_id

    def get(self, pid):
        if pid not in self.by_id:
            return None
        return self.by_id[pid]

    def insert(self, record):
        """Insert a new record and keep the id ordering stable."""
        pid = record["id"]
        if pid in self.by_id:
            return False
        self.by_id[pid] = record
        self.order.append(pid)
        self.sort_ids()
        return True

    def remove(self, pid):
        """Drop a record, returning the removed dict or None."""
        if pid not in self.by_id:
            return None
        record = self.by_id.pop(pid)
        index = 0
        while index < len(self.order):
            if self.order[index] == pid:
                self.order.pop(index)
                break
            index += 1
        return record

    def sort_ids(self):
        """Stable insertion sort over ids keeps scans lexicographic."""
        ids = self.order
        i = 1
        while i < len(ids):
            key = ids[i]
            j = i - 1
            while j >= 0 and ids[j] > key:
                ids[j + 1] = ids[j]
                j -= 1
            ids[j + 1] = key
            i += 1
        return ids

    def ids(self):
        return list(self.order)

    def records(self):
        """Materialise records in ascending id order."""
        out = []
        for pid in self.order:
            out.append(self.by_id[pid])
        return out

    def filter_plan(self, plan):
        """Return records matching a plan, or every record for '*'."""
        picked = []
        for record in self.records():
            if plan == "*" or record["plan"] == plan:
                picked.append(record)
        return picked


def field_value(record, field):
    """Read a comparison field, resolving the derived 'score' field."""
    if field == "score":
        return score_of(record)
    return record[field]
