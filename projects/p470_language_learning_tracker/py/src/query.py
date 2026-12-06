from analytics import all_minutes, progress_bps, word_average

def session_order(session):
    return (session["day"], session["id"])

def unique_days(sessions):
    return len({session["day"] for session in sessions})

def session_bounds(sessions):
    if not sessions:
        return 0, 0
    return min(s["minutes"] for s in sessions), max(s["minutes"] for s in sessions)

def filtered_sessions(state, gid, low, high):
    return [s for s in state["sessions"] if s["gid"] == gid and low <= s["day"] <= high]

def query_goal(state, gid, low, high):
    goal = next(g for g in state["goals"] if g["id"] == gid)
    selected = sorted(filtered_sessions(state, gid, low, high), key=session_order)
    lines = [f"SESSION {s['id']} {s['day']} {s['minutes']}" for s in selected]
    total = sum(s["minutes"] for s in selected)
    days = unique_days(selected)
    low_min, high_min = session_bounds(selected)
    lines.append(f"SESSIONS {len(selected)} {total} {days} {low_min} {high_min}")
    lines.append(f"PROGRESS {progress_bps(all_minutes(state, gid), goal['target'])}")
    count, average = word_average(state, gid)
    lines.append(f"WORDS {count} {average}")
    return lines
