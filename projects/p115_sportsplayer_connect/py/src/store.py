"""Entity containers, capacity limits and index maintenance for the network."""

MAX_PLAYERS = 200
MAX_SESSIONS = 400


class Player:
    def __init__(self, pid, sport, skill, start, end):
        self.pid = pid
        self.sport = sport
        self.skill = skill
        self.start = start
        self.end = end
        self.games = 0

    def overlap(self, other):
        left = self.start if self.start > other.start else other.start
        right = self.end if self.end < other.end else other.end
        if right <= left:
            return 0
        return right - left

    def covers(self, start, end):
        if self.start > start:
            return False
        if end > self.end:
            return False
        return True


class Session:
    def __init__(self, sid, first, second, start, end):
        self.sid = sid
        self.first = first
        self.second = second
        self.start = start
        self.end = end

    def duration(self):
        return self.end - self.start

    def touches(self, pid):
        return self.first == pid or self.second == pid

    def clashes(self, start, end):
        left = self.start if self.start > start else start
        right = self.end if self.end < end else end
        return left < right


class Store:
    def __init__(self):
        self.players = []
        self.sessions = []
        self.next_sid = 1

    def find(self, pid):
        for player in self.players:
            if player.pid == pid:
                return player
        return None

    def open_slot(self):
        if len(self.players) >= MAX_PLAYERS:
            return -1
        return len(self.players)

    def add_player(self, pid, sport, skill, start, end):
        if self.open_slot() < 0:
            return None
        player = Player(pid, sport, skill, start, end)
        self.players.append(player)
        return player

    def remove_player(self, pid):
        index = -1
        for pos in range(len(self.players)):
            if self.players[pos].pid == pid:
                index = pos
                break
        if index < 0:
            return -1
        self.players.pop(index)
        cancelled = 0
        pos = 0
        while pos < len(self.sessions):
            session = self.sessions[pos]
            if session.touches(pid):
                other = session.second if session.first == pid else session.first
                partner = self.find(other)
                if partner is not None and partner.games > 0:
                    partner.games -= 1
                self.sessions.pop(pos)
                cancelled += 1
            else:
                pos += 1
        return cancelled

    def add_session(self, first, second, start, end):
        if len(self.sessions) >= MAX_SESSIONS:
            return -1
        sid = self.next_sid
        self.next_sid += 1
        self.sessions.append(Session(sid, first, second, start, end))
        return sid

    def remove_session(self, sid):
        for pos in range(len(self.sessions)):
            if self.sessions[pos].sid == sid:
                self.sessions.pop(pos)
                return 1
        return 0
