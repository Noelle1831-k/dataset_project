"""Integer analytics and deterministic report formatting."""

import store as data
import query


def bmi_value(weight_tenths, height_cm):
    if weight_tenths is None or height_cm is None:
        return None
    return weight_tenths * 100000 // (height_cm * height_cm)


def report_member(st, mid):
    member = data.find_member(st, mid)
    if member is None:
        return ["ERR E_NOENT"]
    latest = query.latest_map(st, mid)
    lines = ["MEMBER " + mid + " " + member["name"] + " " + str(member["age"])]
    lines.append("VITALS W " + _optional(latest.get("W")) +
                 " H " + _optional(latest.get("H")) +
                 " SYS " + _optional(latest.get("SYS")) +
                 " DIA " + _optional(latest.get("DIA")))
    bmi = bmi_value(latest.get("W"), latest.get("H"))
    lines.append("BMI " + ("NA" if bmi is None else str(bmi)))
    lines.append("BP " + query.bp_category(latest.get("SYS"), latest.get("DIA")))
    goals = query.goals_for(st, mid)
    lines.append("GOALS " + str(len(goals)))
    for goal in goals:
        state = query.goal_state(goal["kind"], latest.get(goal["kind"]), goal["target"])
        lines.append("GOAL " + goal["kind"] + " " + str(goal["target"]) + " " +
                     str(goal["deadline"]) + " " + state)
    events = data.events_for_member(st, mid)
    stats = query.event_stats(events)
    lines.append("EVENTS " + str(stats["total"]) + " " + str(stats["done"]) +
                 " " + str(stats["open"]))
    nxt = stats["next"]
    if nxt is None:
        lines.append("NEXT NONE")
    else:
        lines.append("NEXT " + nxt["eid"] + " " + str(nxt["day"]) + " " + nxt["type"])
    return lines


def report_all(st):
    members = data.members_sorted(st)
    total_age = 0
    for member in members:
        total_age += member["age"]
    average = 0 if not members else total_age // len(members)
    goals = query.goal_counts(st)
    events = query.event_totals(st)
    completion = 0
    if events["total"] > 0:
        completion = events["done"] * 100 // events["total"]
    bp = query.bp_counts(st)
    lines = [
        "MEMBERS " + str(len(members)),
        "AVG_AGE " + str(average),
        "VITALS " + str(data.vital_count(st)),
        "GOALS " + str(goals["total"]) + " " + str(goals["met"]) + " " +
        str(goals["pending"]) + " " + str(goals["nodata"]),
        "EVENTS " + str(events["total"]) + " " + str(events["done"]) + " " +
        str(events["open"]),
        "COMPLETION " + str(completion),
        "BP NORMAL " + str(bp["NORMAL"]),
        "BP ELEVATED " + str(bp["ELEVATED"]),
        "BP HYPERTENSION " + str(bp["HYPERTENSION"]),
        "BP NA " + str(bp["NA"]),
    ]
    return lines


def _optional(value):
    if value is None:
        return "NA"
    return str(value)
