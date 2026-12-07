"""Undo stack plus inverse state replay for the correlator engine."""

UNDO_LIMIT = 256

CREATE = "CREATE"
ADD = "ADD"
DEL = "DEL"


class History:
    def __init__(self):
        self.records = []

    def depth(self):
        return len(self.records)

    def push(self, record):
        if len(self.records) >= UNDO_LIMIT:
            self.records.pop(0)
        self.records.append(record)

    def pop(self):
        if not self.records:
            return None
        return self.records.pop()


def make_record(kind, ds_id, idx=0, x=0, y=0):
    return (kind, ds_id, idx, x, y)


def apply_undo(store, record):
    kind, ds_id, idx, x, y = record
    if kind == CREATE:
        store.drop(ds_id)
        return "OK CREATE " + ds_id
    item = store.get(ds_id)
    if kind == ADD:
        if item is not None and item.size() > 0:
            item.remove_last()
        return "OK ADD " + ds_id
    if item is not None and 0 <= idx <= item.size():
        item.insert(idx, x, y)
    return "OK DEL " + ds_id
