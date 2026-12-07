class Player:
    def __init__(self, name, base_ms):
        self.name = name
        self.remaining = base_ms
        self.used = 0
        self.turns = 0


class GameState:
    def __init__(self):
        self.initialized = False
        self.count = 0
        self.base_ms = 0
        self.inc_ms = 0
        self.alert_ms = 0
        self.active = 0
        self.paused = False
        self.alerts = 0
        self.players = []

    def reset(self, count, base_ms, inc_ms, alert_ms):
        self.initialized = True
        self.count = count
        self.base_ms = base_ms
        self.inc_ms = inc_ms
        self.alert_ms = alert_ms
        self.active = 0
        self.paused = False
        self.alerts = 0
        self.players = [Player("Player" + str(i + 1), base_ms) for i in range(count)]

    def active_player(self):
        return self.players[self.active]

    def snapshot(self):
        players = []
        for p in self.players:
            players.append([p.name, p.remaining, p.used, p.turns])
        return {
            "initialized": self.initialized,
            "count": self.count,
            "base_ms": self.base_ms,
            "inc_ms": self.inc_ms,
            "alert_ms": self.alert_ms,
            "active": self.active,
            "paused": self.paused,
            "alerts": self.alerts,
            "players": players,
        }

    def restore(self, data):
        self.initialized = data["initialized"]
        self.count = data["count"]
        self.base_ms = data["base_ms"]
        self.inc_ms = data["inc_ms"]
        self.alert_ms = data["alert_ms"]
        self.active = data["active"]
        self.paused = data["paused"]
        self.alerts = data["alerts"]
        self.players = []
        for row in data["players"]:
            p = Player(row[0], self.base_ms)
            p.name = row[0]
            p.remaining = row[1]
            p.used = row[2]
            p.turns = row[3]
            self.players.append(p)
