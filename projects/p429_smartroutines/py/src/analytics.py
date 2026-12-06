import store


def global_stats(state):
    ex_count, user_count, plan_count, completed, minutes, calories = store.global_counts(state)
    return "STATS ex=%d users=%d plans=%d completed=%d minutes=%d calories=%d" % (
        ex_count, user_count, plan_count, completed, minutes, calories)


def user_stats(state, uid):
    user = store.get_user(state, uid)
    if user is None:
        return None
    plans = 0
    for plan in state["plans"].values():
        if plan["user_id"] == uid:
            plans += 1
    return "STATS uid=%s sessions=%d plans=%d minutes=%d calories=%d" % (
        uid, user["sessions"], plans, user["total_minutes"], user["total_calories"])


def top_lines(items):
    lines = ["TOP %d" % len(items)]
    for position, item in enumerate(items, 1):
        lines.append("RANK %d %s %d %d %d" % (
            position, item["id"], item["popularity"], item["intensity"], item["calories"]))
    return lines
