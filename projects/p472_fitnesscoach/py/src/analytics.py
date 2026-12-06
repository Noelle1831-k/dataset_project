"""Integer aggregate statistics and per-muscle breakdowns."""

from parser import muscle_rank
from store import find_user


def aggregate(user):
    buckets = {}
    for session in user.sessions:
        row = buckets.get(session.muscle)
        if row is None:
            buckets[session.muscle] = [session.minutes, session.calories]
        else:
            row[0] += session.minutes
            row[1] += session.calories
    return buckets


def breakdown(buckets):
    rows = []
    for muscle, values in buckets.items():
        rows.append((muscle, values[0], values[1]))
    rows.sort(key=lambda row: (-row[2], row[0]))
    return rows


def top_muscle(buckets):
    best = "-"
    best_cal = -1
    for muscle, values in buckets.items():
        if values[1] > best_cal:
            best, best_cal = muscle, values[1]
        elif values[1] == best_cal and muscle < best:
            best = muscle
    return best


def cmd_stat(state, args):
    if len(args) != 2:
        return ["ERR ARG"]
    user = find_user(state, args[1])
    if user is None:
        return ["ERR NOUSER"]
    buckets = aggregate(user)
    sessions = len(user.sessions)
    average = 0
    if sessions > 0:
        average = user.total_cal // sessions
    ranks = sorted(buckets.keys(), key=muscle_rank)
    lines = ["STAT %s %d %d %d %d %s %d" % (
        user.uid, sessions, user.total_min, user.total_cal,
        average, top_muscle(buckets), len(ranks))]
    for row in breakdown(buckets):
        lines.append("MUSCLE %s %d %d" % (row[0], row[1], row[2]))
    return lines
