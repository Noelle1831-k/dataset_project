"""Read-only filtering, snapshots, and aggregate scans."""

import store as data

GOAL_ORDER = ("DIA", "H", "SYS", "W")


def latest_map(st, mid):
    result = {}
    for rec in st["vitals"]:
        if rec["mid"] == mid:
            result[rec["kind"]] = rec["value"]
    return result


def goals_for(st, mid):
    result = []
    for kind in GOAL_ORDER:
        goal = data.find_goal(st, mid, kind)
        if goal is not None:
            result.append(goal)
    return result


def event_stats(events):
    total = len(events)
    done = 0
    next_event = None
    for ev in events:
        if ev["done"]:
            done += 1
        elif next_event is None:
            next_event = ev
    return {"total": total, "done": done, "open": total - done, "next": next_event}


def bp_category(sys_value, dia_value):
    if sys_value is None or dia_value is None:
        return "NA"
    if sys_value < 120 and dia_value < 80:
        return "NORMAL"
    if sys_value < 130 and dia_value < 80:
        return "ELEVATED"
    return "HYPERTENSION"


def goal_state(kind, latest, target):
    if latest is None:
        return "NODATA"
    if kind == "H":
        return "MET" if latest >= target else "PENDING"
    return "MET" if latest <= target else "PENDING"


def metric_candidates(st, kind):
    result = []
    for member in data.members_sorted(st):
        latest = data.latest_vital(st, member["id"], kind)
        if latest is not None:
            result.append((member["id"], latest))
    return result


def goal_counts(st):
    counts = {"total": 0, "met": 0, "pending": 0, "nodata": 0}
    for goal in st["goals"].values():
        latest = data.latest_vital(st, goal["mid"], goal["kind"])
        state = goal_state(goal["kind"], latest, goal["target"])
        counts["total"] += 1
        if state == "MET":
            counts["met"] += 1
        elif state == "PENDING":
            counts["pending"] += 1
        else:
            counts["nodata"] += 1
    return counts


def bp_counts(st):
    counts = {"NORMAL": 0, "ELEVATED": 0, "HYPERTENSION": 0, "NA": 0}
    for member in data.members_sorted(st):
        latest = latest_map(st, member["id"])
        category = bp_category(latest.get("SYS"), latest.get("DIA"))
        counts[category] += 1
    return counts


def event_totals(st):
    events = data.all_events_sorted(st)
    return event_stats(events)
