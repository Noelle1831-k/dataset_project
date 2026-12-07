"""Domain entities, status constants, builders and invariant checks."""

SKILLS = ("vocab", "grammar", "listening", "speaking", "reading", "writing")
STATUS_PLANNED = "planned"
STATUS_COMPLETED = "completed"
SCORE_MIN = 0
SCORE_MAX = 10000
MIN_PLAN = 5
MAX_PLAN = 600
MIN_DIFFICULTY = 1
MAX_DIFFICULTY = 5
MAX_ID = 999999


class DomainError(Exception):
    """Domain invariant violation, mapped to an ERR code by ops."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


class Session:
    """A single scheduled language-practice unit."""

    __slots__ = ("sid", "lang", "skill", "minutes", "difficulty",
                 "status", "actual", "score", "logs")

    def __init__(self, sid, lang, skill, minutes, difficulty):
        self.sid = sid
        self.lang = lang
        self.skill = skill
        self.minutes = minutes
        self.difficulty = difficulty
        self.status = STATUS_PLANNED
        self.actual = 0
        self.score = 0
        self.logs = 0

    def copy(self):
        """Detached snapshot used by the journal for rollback."""
        clone = Session(self.sid, self.lang, self.skill, self.minutes, self.difficulty)
        clone.status = self.status
        clone.actual = self.actual
        clone.score = self.score
        clone.logs = self.logs
        return clone

    def row(self):
        """Canonical ROW line for FILTER output."""
        return ("ROW id={} lang={} skill={} minutes={} difficulty={} "
                "score={} status={} actual={}").format(
            self.sid, self.lang, self.skill, self.minutes,
            self.difficulty, self.score, self.status, self.actual)


def build_session(sid, lang, skill, minutes, difficulty):
    """Construct a validated planned session."""
    if skill not in SKILLS:
        raise DomainError("BAD_SKILL")
    if minutes < MIN_PLAN or minutes > MAX_PLAN:
        raise DomainError("RANGE")
    if difficulty < MIN_DIFFICULTY or difficulty > MAX_DIFFICULTY:
        raise DomainError("RANGE")
    return Session(sid, lang, skill, minutes, difficulty)


def apply_log(session, minutes, score):
    """Accumulate a practice log, keeping the best score achieved."""
    if minutes < 1 or minutes > MAX_PLAN:
        raise DomainError("RANGE")
    if score < SCORE_MIN or score > SCORE_MAX:
        raise DomainError("RANGE")
    session.actual = session.actual + minutes
    session.logs = session.logs + 1
    session.status = STATUS_COMPLETED
    if score > session.score:
        session.score = score
    return session


def pace_bps(session):
    """Integer basis-point pace; no floating point division."""
    if session.minutes <= 0:
        return 0
    return (session.actual * 10000) // session.minutes


def is_overrun(session):
    """Policy flag: actual minutes exceeded the planned budget."""
    return 1 if session.actual > session.minutes else 0
