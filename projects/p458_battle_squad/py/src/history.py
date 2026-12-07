from store import find_unit, remove_unit, restore_unit


class History:
    def __init__(self):
        self.entries = []

    def clear(self):
        self.entries = []

    def record(self, kind, data):
        self.entries.append({"kind": kind, "data": data})

    def undo(self, state):
        if not self.entries:
            return None
        entry = self.entries.pop()
        kind = entry["kind"]
        data = entry["data"]
        if kind == "RECRUIT":
            remove_unit(state, data)
            return kind, data
        if kind == "DISMISS":
            restore_unit(state, data)
            return kind, data["uid"]
        if kind == "DEPLOY":
            unit = find_unit(state, data)
            if unit is not None:
                unit.deployed = False
            return kind, data
        return None
