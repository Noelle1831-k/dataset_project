from parser import evaluate_expression

MAX_HISTORY = 1024
MAX_VARS = 256


class History:
    def __init__(self):
        self.entries = []

    def record_set(self, store, name):
        self.entries.append({
            "kind": "set",
            "name": name,
            "old_exists": store.contains(name),
            "old_value": store.get(name),
        })

    def record_delete(self, store, name):
        self.entries.append({
            "kind": "delete",
            "name": name,
            "old_exists": True,
            "old_value": store.get(name),
        })

    def depth(self):
        return len(self.entries)

    def undo(self, store):
        if not self.entries:
            return False
        action = self.entries.pop()
        name = action["name"]
        if action["old_exists"]:
            if not store.contains(name) and store.size() >= MAX_VARS:
                return False
            store.set(name, action["old_value"])
        else:
            store.delete(name)
        return True


def cmd_set(store, history, name, expression):
    if not store.contains(name) and store.size() >= MAX_VARS:
        return "ERR CAPACITY"
    value, code = evaluate_expression(expression, store.variables)
    if code is not None:
        return "ERR " + code
    history.record_set(store, name)
    store.set(name, value)
    return "OK " + name + " " + str(value)


def cmd_delete(store, history, name):
    if not store.contains(name):
        return "ERR UNKNOWN"
    history.record_delete(store, name)
    store.delete(name)
    return "OK " + name


def cmd_eval(store, expression):
    value, code = evaluate_expression(expression, store.variables)
    if code is not None:
        return "ERR " + code
    return "RESULT " + str(value)
