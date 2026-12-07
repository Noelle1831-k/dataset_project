"""Record construction, validation and ordered in-memory storage."""

from parser import MAX_FILES


def make_entry(fid, lang, kind, loc, blank, comment, cplx):
    return {
        "id": fid,
        "lang": lang,
        "kind": kind,
        "loc": loc,
        "blank": blank,
        "comment": comment,
        "cplx": cplx,
    }


def code_lines(entry):
    return entry["loc"] - entry["blank"] - entry["comment"]


def valid_entry(entry):
    if not entry["id"]:
        return False
    if entry["loc"] < 1 or entry["blank"] < 0 or entry["comment"] < 0:
        return False
    if entry["blank"] + entry["comment"] > entry["loc"]:
        return False
    if entry["cplx"] < 0:
        return False
    return True


class Store:
    def __init__(self):
        self.files = {}
        self.revision = 0

    def size(self):
        return len(self.files)

    def has(self, fid):
        return fid in self.files

    def get(self, fid):
        return self.files.get(fid)

    def put(self, entry):
        if entry["id"] not in self.files and len(self.files) >= MAX_FILES:
            return False
        self.files[entry["id"]] = entry
        self.revision += 1
        return True

    def remove(self, fid):
        if fid in self.files:
            del self.files[fid]
            self.revision += 1
            return True
        return False

    def all_entries(self):
        return [self.files[fid] for fid in sorted(self.files)]

    def snapshot(self):
        return {fid: dict(entry) for fid, entry in self.files.items()}

    def restore(self, snap):
        self.files = {fid: dict(entry) for fid, entry in snap.items()}
        self.revision += 1
