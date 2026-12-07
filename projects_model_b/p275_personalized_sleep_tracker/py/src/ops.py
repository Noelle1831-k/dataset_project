"""Stateful profile commands, policy checks and journal commits."""
from lexer import ParseError, require, decode_user, decode_int, range_int
from domain import decode_hhmm, encode_hhmm, validate_date, make_user, make_log, score_for
from domain import MIN_GOAL, MAX_GOAL

class Engine:
    """Application context shared by every command handler."""
    def __init__(self, repo, journal):
        self.repo = repo
        self.journal = journal

def commit(engine):
    """Advance one version and capture the resulting state."""
    engine.repo.version += 1
    engine.journal.capture(engine.repo)

def handle_register(engine, pairs):
    """Create a personalized sleep profile."""
    require(pairs, ("user", "bed", "wake", "goal"), {"user", "bed", "wake", "goal"})
    uid = decode_user(pairs["user"])
    if engine.repo.get_user(uid) is not None:
        raise ParseError("ERR EXISTS")
    bed = decode_hhmm(pairs["bed"])
    wake = decode_hhmm(pairs["wake"])
    goal = range_int(pairs["goal"], MIN_GOAL, MAX_GOAL)
    engine.repo.add_user(make_user(uid, bed, wake, goal))
    commit(engine)
    return f"OK REGISTER user={uid}"

def handle_log(engine, pairs):
    """Record a night and report its computed score."""
    require(pairs, ("user", "date", "quality", "caffeine", "exercise"),
            {"user", "date", "quality", "caffeine", "exercise"})
    uid = decode_user(pairs["user"])
    user = engine.repo.get_user(uid)
    if user is None:
        raise ParseError("ERR NOT_FOUND")
    date = validate_date(pairs["date"])
    quality = range_int(pairs["quality"], 0, 100)
    caffeine = range_int(pairs["caffeine"], 0, 10)
    exercise = range_int(pairs["exercise"], 0, 10)
    engine.repo.add_log(make_log(uid, date, quality, caffeine, exercise))
    commit(engine)
    return f"OK LOG user={uid} quality={quality} score={score_for(user)}"

def handle_update(engine, pairs):
    """Change exactly one schedule field on an existing profile."""
    require(pairs, ("user",), {"user", "bed", "wake", "goal"})
    uid = decode_user(pairs["user"])
    fields = [key for key in ("bed", "wake", "goal") if key in pairs]
    if len(fields) != 1:
        raise ParseError("ERR SYNTAX")
    user = engine.repo.get_user(uid)
    if user is None:
        raise ParseError("ERR NOT_FOUND")
    field = fields[0]
    if field == "goal":
        value = range_int(pairs[field], MIN_GOAL, MAX_GOAL)
    else:
        value = decode_hhmm(pairs[field])
    setattr(user, field, value)
    commit(engine)
    shown = encode_hhmm(value) if field != "goal" else str(value)
    return f"OK UPDATE user={uid} {field}={shown}"

def handle_remove(engine, pairs):
    """Remove a profile and its entire history."""
    require(pairs, ("user",), {"user"})
    uid = decode_user(pairs["user"])
    if engine.repo.get_user(uid) is None:
        raise ParseError("ERR NOT_FOUND")
    engine.repo.remove_user(uid)
    commit(engine)
    return f"OK REMOVE user={uid}"

def handle_rollback(engine, pairs):
    """Replay a prior journal image."""
    require(pairs, ("steps",), {"steps"})
    steps = decode_int(pairs["steps"])
    if steps < 1:
        raise ParseError("ERR ROLLBACK")
    target = engine.journal.rollback(engine.repo, steps)
    return f"OK ROLLBACK version={target}"
