from store import copy_route


class History:
    def __init__(self):
        self.ops = []

    def push(self, kind, route):
        self.ops.append({"kind": kind, "route": copy_route(route)})

    def undo(self, store):
        if len(self.ops) == 0:
            return "ERR EMPTY_HISTORY"
        op = self.ops.pop()
        kind = op["kind"]
        route = op["route"]
        if kind == "ADD":
            store.remove(route["id"])
        elif kind == "UPDATE":
            current = store.find(route["id"])
            if current is not None:
                current["duration"] = route["duration"]
                current["cost"] = route["cost"]
                current["traffic"] = route["traffic"]
        else:
            store.add(route)
        return "OK UNDO " + kind + " " + route["id"]
