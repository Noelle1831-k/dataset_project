"""Aggregate workout statistics, streaks, and favorite activity."""

from query import collect_for_user
import store as storelib

CATEGORY_ORDER = ("strength", "cardio", "mobility")


def longest_streak(days):
    longest = 0
    current = 0
    previous = None
    for day in sorted(days):
        if previous is not None and day == previous + 1:
            current += 1
        else:
            current = 1
        if current > longest:
            longest = current
        previous = day
    return longest


def favorite_exercise(logs):
    totals = {}
    for log in logs:
        eid = log["eid"]
        totals[eid] = totals.get(eid, 0) + log["minutes"]
    best_eid = "-"
    best_minutes = 0
    for eid in sorted(totals.keys()):
        if totals[eid] > best_minutes:
            best_eid = eid
            best_minutes = totals[eid]
    return best_eid, best_minutes


def compute_stats(store, uid):
    logs = collect_for_user(store, uid)
    sessions = len(logs)
    total = 0
    category_counts = {name: 0 for name in CATEGORY_ORDER}
    days = set()
    for log in logs:
        total += log["minutes"]
        days.add(log["day"])
        exercise = storelib.find_exercise(store, log["eid"])
        if exercise is not None and exercise["category"] in category_counts:
            category_counts[exercise["category"]] += 1
    average = total // sessions if sessions > 0 else 0
    favorite_eid, favorite_minutes = favorite_exercise(logs)
    return {
        "uid": uid,
        "sessions": sessions,
        "total": total,
        "average": average,
        "streak": longest_streak(days),
        "active_days": len(days),
        "categories": category_counts,
        "favorite_eid": favorite_eid,
        "favorite_minutes": favorite_minutes,
    }
