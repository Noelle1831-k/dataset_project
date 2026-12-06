"""Integer-only aggregate statistics and report formatting."""

from parser import ID_LIMIT, is_token
from store import find_member, sessions_for
from query import muscle_of, distinct_exercises


def member_report(store, member):
    """Six fixed lines of per-member analytics."""
    sessions = sessions_for(store, member["id"])
    count = len(sessions)
    minutes = 0
    load = 0
    rpe_sum = 0
    tally = {}
    for sess in sessions:
        minutes += sess["minutes"]
        load += sess["minutes"] * sess["rpe"]
        rpe_sum += sess["rpe"]
        muscle = muscle_of(store, sess["exercise"])
        if len(muscle) == 0:
            continue
        tally[muscle] = tally.get(muscle, 0) + 1
    if count > 0:
        avg_centi = (rpe_sum * 100) // count
    else:
        avg_centi = 0
    unique = distinct_exercises(sessions)
    best_muscle = "NONE"
    best_count = 0
    for muscle in sorted(tally.keys()):
        if tally[muscle] > best_count:
            best_muscle = muscle
            best_count = tally[muscle]
    lines = []
    lines.append("STATS %s SESSIONS %d" % (member["id"], count))
    lines.append("STATS %s MINUTES %d" % (member["id"], minutes))
    lines.append("STATS %s LOAD %d" % (member["id"], load))
    lines.append("STATS %s AVG_RPE_CENTI %d" % (member["id"], avg_centi))
    lines.append("STATS %s UNIQUE %d" % (member["id"], unique))
    lines.append("STATS %s TOP %s %d" % (member["id"], best_muscle, best_count))
    return lines


def global_report(store):
    """Library-wide counters used by STATS *."""
    minutes = 0
    for sess in store.sessions:
        minutes += sess["minutes"]
    lines = []
    lines.append("STATS * EXERCISES %d" % len(store.exercises))
    lines.append("STATS * MEMBERS %d" % len(store.members))
    lines.append("STATS * SESSIONS %d" % len(store.sessions))
    lines.append("STATS * MINUTES %d" % minutes)
    return lines


def cmd_stats(store, toks):
    """STATS member|*"""
    if len(toks) != 2:
        return ["ERR BAD_ARGS"]
    target = toks[1]
    if target == "*":
        return global_report(store)
    if not is_token(target, ID_LIMIT):
        return ["ERR BAD_ID"]
    member = find_member(store, target)
    if member is None:
        return ["ERR NO_MEMBER"]
    return member_report(store, member)
