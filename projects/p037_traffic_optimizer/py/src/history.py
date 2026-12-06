"""LIFO mutation journal whose inverse transitions restore exact road state."""


class History:
    def __init__(self):
        self.entries = []

    def record_add(self, road):
        self.entries.append({"action": "ADD", "road": road})

    def record_update(self, road, old_congestion, old_accidents):
        self.entries.append(
            {
                "action": "UPDATE",
                "road": road,
                "congestion": old_congestion,
                "accidents": old_accidents,
            }
        )

    def record_delete(self, road):
        self.entries.append({"action": "DEL", "road": road})

    def undo(self, store):
        if not self.entries:
            return None
        record = self.entries.pop()
        action = record["action"]
        road = record["road"]
        if action == "ADD":
            if road.active:
                store.deactivate(road)
        elif action == "UPDATE":
            road.congestion = record["congestion"]
            road.accidents = record["accidents"]
            if not road.active:
                store.activate(road)
        elif action == "DEL":
            if not road.active:
                store.activate(road)
        return action

    def size(self):
        return len(self.entries)
