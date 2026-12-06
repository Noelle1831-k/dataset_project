"""State changing commands with invariant enforcement."""

from store import User, SCORE_MIN, SCORE_MAX, SCORE_READY

ERR_DUP_USER = "ERR DUP_USER"
ERR_NO_USER = "ERR NO_USER"


def clamp_score(value):
    if value < SCORE_MIN:
        return SCORE_MIN
    if value > SCORE_MAX:
        return SCORE_MAX
    return value


def create_user(store, history, uid, name):
    """Register a new member; returns an error code or None."""
    if store.find(uid) is not None:
        return ERR_DUP_USER
    user = User(uid, name)
    store.insert(user)
    history.record(uid, None)
    return None


def apply_score(store, history, uid, skill, delta):
    """Shift one skill column by a signed delta, clamped to the legal band."""
    user = store.find(uid)
    if user is None:
        return ERR_NO_USER, 0
    history.record(uid, user.clone())
    value = clamp_score(user.scores[skill] + delta)
    user.scores[skill] = value
    return None, value


def apply_log(store, history, uid, skill, minutes):
    """Record practice minutes: score grows by 1 per 10 minutes, xp by 1 per minute."""
    user = store.find(uid)
    if user is None:
        return ERR_NO_USER, 0
    history.record(uid, user.clone())
    gain = minutes // 10
    value = clamp_score(user.scores[skill] + gain)
    user.scores[skill] = value
    user.xp += minutes
    user.minutes += minutes
    return None, value


def set_goal(store, history, uid, skill, target):
    """Attach a target score to a skill column; 0 clears the goal."""
    user = store.find(uid)
    if user is None:
        return ERR_NO_USER
    history.record(uid, user.clone())
    user.goals[skill] = target
    return None


def delete_user(store, history, uid):
    """Drop a member and remember their full state for rollback."""
    user = store.find(uid)
    if user is None:
        return ERR_NO_USER, ""
    history.record(uid, user.clone())
    name = user.name
    store.drop(uid)
    return None, name


def goal_ready(user, skill):
    """A goal counts as achieved only when it is set and the score meets it."""
    target = user.goals[skill]
    if target <= 0:
        return False
    return user.scores[skill] >= target


def ready_count(user):
    """Count achieved goals across the three columns."""
    hits = 0
    for skill in range(3):
        if goal_ready(user, skill):
            hits += 1
    return hits


def is_active(user, skill):
    """Threshold predicate used by the statistics report."""
    return user.scores[skill] >= SCORE_READY
