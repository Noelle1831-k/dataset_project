from analytics import all_minutes, progress_bps

def goal_metrics(state, goal):
    minutes = all_minutes(state, goal["id"])
    return (goal["id"], progress_bps(minutes, goal["target"]), minutes)

def rank_key(row):
    gid, progress, minutes = row
    return (-progress, -minutes, gid)

def rank_source(state):
    rows = []
    for goal in state["goals"]:
        rows.append(goal_metrics(state, goal))
    return rows

def rank_rows(state):
    rows = rank_source(state)
    rows.sort(key=rank_key)
    return rows

def rank_goals(state, limit):
    rows = rank_rows(state)
    chosen = rows[:limit]
    result = []
    for pos, row in enumerate(chosen):
        result.append(f"RANK {pos + 1} {row[0]} {row[1]} {row[2]}")
    return result
