MAX_EVENTS = 64
MAX_TEAMS = 16
MAX_ACTIONS = 512


class Store:
    def __init__(self):
        self.reset()

    def reset(self):
        self.events = []

    def find_index(self, event_id):
        index = 0
        for event in self.events:
            if event["id"] == event_id:
                return index
            index += 1
        return -1

    def get(self, event_id):
        index = self.find_index(event_id)
        if index < 0:
            return None
        return self.events[index]

    def add(self, event_id, sport, date, location, capacity):
        if len(self.events) >= MAX_EVENTS:
            return None
        event = {
            "id": event_id,
            "sport": sport,
            "date": date,
            "location": location,
            "capacity": capacity,
            "total_players": 0,
            "team_ids": [],
            "referee": "",
            "played": 0,
            "home_score": 0,
            "away_score": 0,
        }
        self.events.append(event)
        return event

    def restore(self, snapshot):
        if len(self.events) >= MAX_EVENTS:
            return False
        copy = dict(snapshot)
        copy["team_ids"] = list(snapshot["team_ids"])
        self.events.append(copy)
        return True

    def remove(self, event_id):
        index = self.find_index(event_id)
        if index < 0:
            return None
        removed = self.events.pop(index)
        return removed

    def team_index(self, event, team_id):
        index = 0
        for value in event["team_ids"]:
            if value == team_id:
                return index
            index += 1
        return -1

    def add_team(self, event, team_id, players):
        if len(event["team_ids"]) >= MAX_TEAMS:
            return False
        event["team_ids"].append(team_id)
        event["total_players"] += players
        return True

    def remove_team(self, event, team_id, players):
        index = self.team_index(event, team_id)
        if index < 0:
            return False
        event["team_ids"].pop(index)
        event["total_players"] -= players
        return True
