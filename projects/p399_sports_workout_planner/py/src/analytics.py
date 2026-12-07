"""Aggregate reports, progress basis points and deterministic coaching tips."""

import ranking

LOAD_CAPS = {"CUT": 5, "BULK": 8, "ENDURANCE": 6, "RECOVERY": 3}


def summarize(state):
    items = state["exercises"]
    total = len(items)
    planned = 0
    done = 0
    sessions = 0
    reps_total = 0
    score_total = 0
    for rec in items:
        planned += rec["duration"]
        sessions += rec["sessions"]
        reps_total += rec["total_reps"]
        score_total += ranking.record_score(rec)
        if rec["sessions"] > 0:
            done += 1
    avg_score = 0 if total == 0 else score_total // total
    target = state["target"]
    progress = 0
    if target > 0:
        progress = min(10000, planned * 10000 // target)
    best = ranking.best_record(state)
    top_id = best["id"] if best is not None else "-"
    return {
        "total": total,
        "planned": planned,
        "done": done,
        "sessions": sessions,
        "reps": reps_total,
        "avg": avg_score,
        "target": target,
        "progress": progress,
        "top": top_id,
    }


def format_stats(state):
    stats = summarize(state)
    return ("STATS total=%d planned=%d done=%d sessions=%d reps=%d "
            "avg=%d target=%d progress=%d top=%s" % (
                stats["total"], stats["planned"], stats["done"],
                stats["sessions"], stats["reps"], stats["avg"],
                stats["target"], stats["progress"], stats["top"]))


def recovery_days(state):
    days = 2 if state["target"] >= 300 else 1
    if state["sport"] in ("SWIM", "HIIT"):
        days += 1
    if days > 3:
        days = 3
    return days


def format_tips(state):
    sport = state["sport"]
    pct = LOAD_CAPS[state["goal"]]
    days = recovery_days(state)
    return [
        "TIP warmup 10min mobility before %s" % sport,
        "TIP load cap %d%% weekly increase" % pct,
        "TIP recovery %d days per week" % days,
    ]
