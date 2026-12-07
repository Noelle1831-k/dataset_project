MAX_HISTORY = 2048


class History:
    def __init__(self):
        self.records = []
        self.undos = 0
        self.steps = 0

    def clear(self):
        self.records = []
        self.undos = 0
        self.steps = 0

    def can_push(self):
        return len(self.records) < MAX_HISTORY

    def record_set(self, r, c, old_value):
        if not self.can_push():
            return False
        self.records.append(("SET", r, c, old_value))
        return True

    def record_step(self, r, c, value):
        if not self.can_push():
            return False
        self.records.append(("STEP", r, c, value))
        self.steps += 1
        return True

    def pop_record(self):
        if len(self.records) == 0:
            return None
        return self.records.pop()


def undo_last(store, hist):
    record = hist.pop_record()
    if record is None:
        return "ERR HISTORY_EMPTY"
    kind = record[0]
    if kind == "SET":
        store.put(record[1], record[2], record[3])
    else:
        store.pop_path()
        hist.steps -= 1
    hist.undos += 1
    return kind
