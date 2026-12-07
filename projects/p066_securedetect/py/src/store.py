"""In-memory alert table with deterministic indexing and capacity control."""

from parser import STATUS_ACTIVE


class Alert:
    def __init__(self, aid, atype, severity, src, score, status):
        self.aid = aid
        self.atype = atype
        self.severity = severity
        self.src = src
        self.score = score
        self.status = status

    def clone(self):
        return Alert(self.aid, self.atype, self.severity, self.src,
                     self.score, self.status)


class Store:
    def __init__(self, capacity=500):
        self.alerts = {}
        self.capacity = capacity

    def size(self):
        return len(self.alerts)

    def contains(self, aid):
        return aid in self.alerts

    def get(self, aid):
        return self.alerts.get(aid)

    def put(self, alert):
        self.alerts[alert.aid] = alert

    def remove(self, aid):
        if aid not in self.alerts:
            return None
        return self.alerts.pop(aid)

    def is_full(self):
        return len(self.alerts) >= self.capacity

    def sorted_alerts(self):
        return [self.alerts[k] for k in sorted(self.alerts.keys())]

    def active_alerts(self):
        result = []
        for key in sorted(self.alerts.keys()):
            alert = self.alerts[key]
            if alert.status == STATUS_ACTIVE:
                result.append(alert)
        return result
