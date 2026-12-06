import store as store_mod


class History:
    def __init__(self):
        self.records = []

    def clear(self):
        self.records = []

    def push(self, action):
        if len(self.records) >= store_mod.MAX_ACTIONS:
            self.records.pop(0)
        self.records.append(action)

    def record_add(self, event_id):
        self.push({"kind": "ADD", "event_id": event_id})

    def record_register(self, event_id, team_id, players):
        self.push({
            "kind": "REGISTER",
            "event_id": event_id,
            "team_id": team_id,
            "players": players,
        })

    def record_assign(self, event_id):
        self.push({"kind": "ASSIGN", "event_id": event_id})

    def record_result(self, event_id):
        self.push({"kind": "RESULT", "event_id": event_id})

    def record_remove(self, snapshot):
        self.push({"kind": "REMOVE", "snapshot": snapshot})

    def undo(self, state):
        if not self.records:
            return False
        action = self.records.pop()
        kind = action["kind"]
        if kind == "ADD":
            state.remove(action["event_id"])
            return True
        if kind == "REMOVE":
            return state.restore(action["snapshot"])
        event = state.get(action["event_id"])
        if event is None:
            return False
        if kind == "REGISTER":
            state.remove_team(event, action["team_id"], action["players"])
            return True
        if kind == "ASSIGN":
            event["referee"] = ""
            return True
        if kind == "RESULT":
            event["played"] = 0
            event["home_score"] = 0
            event["away_score"] = 0
            return True
        return False
