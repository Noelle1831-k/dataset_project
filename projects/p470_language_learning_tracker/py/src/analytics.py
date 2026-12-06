def progress_bps(total_minutes, target):
    if target <= 0:
        return 0
    raw = (total_minutes * 10000) // target
    return raw if raw < 10000 else 10000

def all_minutes(state, gid):
    total = 0
    for session in state["sessions"]:
        if session["gid"] == gid:
            total += session["minutes"]
    return total

def word_average(state, gid):
    count = 0
    total = 0
    for word in state["words"]:
        if word["gid"] == gid:
            count += 1
            total += word["mastery"]
    if count == 0:
        return 0, 0
    return count, total // count
