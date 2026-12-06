"""In-memory session store and entity helpers."""
MAX_LOGGED = 100000


class Session:
    def __init__(self, sid, skill, minutes, priority, logged=0):
        self.sid = sid
        self.skill = skill
        self.minutes = minutes
        self.priority = priority
        self.logged = logged

    def snapshot(self):
        return {
            "sid": self.sid,
            "skill": self.skill,
            "minutes": self.minutes,
            "priority": self.priority,
            "logged": self.logged,
        }


def build_session(payload):
    sid, skill, minutes, priority = payload
    return Session(sid, skill, minutes, priority)


def rebuild_session(record):
    return Session(
        record["sid"],
        record["skill"],
        record["minutes"],
        record["priority"],
        record["logged"],
    )


class Store:
    def __init__(self):
        self.sessions = {}

    def has(self, sid):
        return sid in self.sessions

    def get(self, sid):
        return self.sessions.get(sid)

    def put(self, session):
        self.sessions[session.sid] = session

    def drop(self, sid):
        if sid in self.sessions:
            del self.sessions[sid]

    def count(self):
        return len(self.sessions)

    def ordered(self):
        return [self.sessions[key] for key in sorted(self.sessions.keys())]

    def for_skill(self, skill):
        found = []
        for session in self.ordered():
            if session.skill == skill:
                found.append(session)
        return found

    def target_total(self):
        total = 0
        for session in self.ordered():
            total += session.minutes
        return total

    def logged_total(self):
        total = 0
        for session in self.ordered():
            total += session.logged
        return total

    def priority_total(self):
        total = 0
        for session in self.ordered():
            total += session.priority
        return total

    def minutes_histogram(self):
        values = []
        for session in self.ordered():
            values.append(session.minutes)
        return sorted(values)
