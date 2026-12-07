from parser import MAX_EVENTS, MAX_RULES, MAX_ALERTS, MAX_HISTORY


class Engine:
    def __init__(self):
        self.events = []
        self.rules = []
        self.alerts = []
        self.history = []
        self.next_alert = 1

    def find_event(self, event_id):
        for index, event in enumerate(self.events):
            if event["id"] == event_id:
                return index
        return -1

    def find_rule(self, rule_id):
        for index, rule in enumerate(self.rules):
            if rule["id"] == rule_id:
                return index
        return -1

    def find_alert(self, alert_id):
        for index, alert in enumerate(self.alerts):
            if alert["id"] == alert_id:
                return index
        return -1

    def remove_event(self, index):
        self.events.pop(index)

    def remove_rule(self, index):
        self.rules.pop(index)

    def event_capacity(self):
        return len(self.events) < MAX_EVENTS

    def rule_capacity(self):
        return len(self.rules) < MAX_RULES

    def alert_capacity(self):
        return len(self.alerts) < MAX_ALERTS

    def history_capacity(self):
        return len(self.history) < MAX_HISTORY

    def reset(self):
        self.events = []
        self.rules = []
        self.alerts = []
        self.history = []
        self.next_alert = 1
