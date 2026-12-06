"""LIFO undo stack that replays inverse mutations deterministically."""

LIMIT = 200
NUMERIC_FIELDS = ("orbit_days", "radius_km", "distance_km", "discovered")


class History:
    def __init__(self):
        self.actions = []

    def push(self, action):
        self.actions.append(action)
        while len(self.actions) > LIMIT:
            self.actions.pop(0)

    def size(self):
        return len(self.actions)

    def undo(self, store):
        if not self.actions:
            return "ERR EMPTY_HISTORY"
        action = self.actions.pop()
        if action["kind"] == "ADD":
            store.remove(action["snap"].bid)
        elif action["kind"] == "DEL":
            store.insert(action["snap"].clone())
        else:
            body = store.get(action["snap"].bid)
            if body is None:
                return "ERR NOT_FOUND"
            if action["numeric"]:
                body.set_field(action["field"], action["old_num"])
            else:
                body.set_field(action["field"], action["old_text"])
        return action["kind"]


def record_add(hist, body):
    hist.push({"kind": "ADD", "snap": body.clone(), "field": "",
               "numeric": False, "old_num": 0, "old_text": ""})


def record_del(hist, body):
    hist.push({"kind": "DEL", "snap": body.clone(), "field": "",
               "numeric": False, "old_num": 0, "old_text": ""})


def record_update(hist, body, field, old_value):
    numeric = field in NUMERIC_FIELDS
    hist.push({"kind": "UPDATE", "snap": body.clone(), "field": field,
               "numeric": numeric,
               "old_num": old_value if numeric else 0,
               "old_text": old_value if not numeric else ""})


def handle_undo(store, hist):
    action = hist.undo(store)
    if action.startswith("ERR "):
        return [action]
    return ["OK UNDO " + action]
