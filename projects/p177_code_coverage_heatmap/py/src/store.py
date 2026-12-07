"""Entity container and coverage arithmetic for the heatmap engine."""

from parser import valid_name, is_int_token, to_int


class Record:
    def __init__(self, file_id, module, total, covered):
        self.file_id = file_id
        self.module = module
        self.total = total
        self.covered = covered


class Store:
    def __init__(self):
        self.files = {}
        self.modules = {}

    def find(self, file_id):
        return self.files.get(file_id, None)

    def insert(self, rec):
        self.files[rec.file_id] = rec
        bucket = self.modules.get(rec.module, None)
        if bucket is None:
            bucket = set()
            self.modules[rec.module] = bucket
        bucket.add(rec.file_id)

    def remove(self, file_id):
        rec = self.files.pop(file_id, None)
        if rec is not None:
            bucket = self.modules.get(rec.module, None)
            if bucket is not None:
                bucket.discard(file_id)
                if len(bucket) == 0:
                    self.modules.pop(rec.module, None)
        return rec

    def count(self):
        return len(self.files)


def coverage_bp(total, covered):
    if total <= 0:
        return 0
    return (covered * 10000) // total


def record_bp(rec):
    return coverage_bp(rec.total, rec.covered)


def band_for(bp):
    if bp <= 0:
        return "X"
    if bp < 2500:
        return "L"
    if bp < 5000:
        return "M"
    if bp < 7500:
        return "H"
    if bp < 10000:
        return "V"
    return "F"


def sorted_ids(store):
    ids = list(store.files.keys())
    ids.sort()
    return ids


def module_ids(store, module):
    if module == "*":
        return sorted_ids(store)
    bucket = store.modules.get(module, None)
    if bucket is None:
        return []
    ids = list(bucket)
    ids.sort()
    return ids


def parse_positive(token):
    if not is_int_token(token):
        return -1
    value = to_int(token)
    if value <= 0:
        return -1
    return value


def parse_bounded(token, low, high):
    if not is_int_token(token):
        return -1
    value = to_int(token)
    if value < low or value > high:
        return -1
    return value


def parse_module(args, index):
    if len(args) <= index:
        return "*"
    token = args[index]
    if token == "*":
        return "*"
    if not valid_name(token):
        return None
    return token
