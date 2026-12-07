"""Integer statistics, progression scoring, and report formatting."""

from lexer import read_int, valid_id


def _rounds(values):
    """Return mean, median, nearest-rank p90, min, and max as integers."""
    if not values:
        return (0, 0, 0, 0, 0)
    ordered = sorted(values)
    size = len(ordered)
    total = 0
    for value in ordered:
        total += value
    mean = total // size
    if size % 2 == 1:
        median = ordered[size // 2]
    else:
        median = (ordered[size // 2 - 1] + ordered[size // 2]) // 2
    rank = (90 * size + 99) // 100 - 1
    p90 = ordered[rank]
    return (mean, median, p90, ordered[0], ordered[-1])


def report_user(repo, args):
    if any(key != "user" for key in args):
        return ["ERR FIELD"]
    if "user" not in args:
        return ["ERR VALUE"]
    user_id = args["user"]
    if not valid_id(user_id):
        return ["ERR VALUE"]
    user = repo.get(user_id)
    if user is None:
        return ["ERR NOT_FOUND"]
    if user.plan is None:
        loads = []
        plan_id = "none"
        state = "NONE"
    else:
        loads = [session.load for session in user.plan.sessions]
        plan_id = user.plan.plan_id
        state = "ACTIVE" if user.plan.revision == user.revision else "STALE"
    mean, median, p90, low, high = _rounds(loads)
    total_load = user.plan.total_load if user.plan is not None else 0
    score = total_load * user.adherence // 100
    lines = [
        "OK REPORT " + user_id,
        "PROFILE id=%s level=%d goal=%s days=%d minutes=%d equipment=%s adherence=%d" %
        (user.user_id, user.level, user.goal, user.days, user.minutes,
         user.equipment, user.adherence),
        "PLAN %s sessions=%d rest=%d weekly=%d load=%d state=%s" %
        (plan_id, len(loads), 7 - user.days,
         user.plan.weekly_minutes if user.plan is not None else 0,
         total_load, state),
        "LOAD mean=%d median=%d p90=%d min=%d max=%d" %
        (mean, median, p90, low, high),
        "SCORE value=%d" % score,
        "PROGRESS user=%d plan=%d" %
        (user.revision, user.plan.revision if user.plan is not None else 0),
    ]
    if user.plan is None:
        lines.append("ALERT NO_PLAN")
    elif state == "STALE":
        lines.append("ALERT PLAN_STALE")
    if user.adherence < 40:
        lines.append("ALERT LOW_ADHERENCE")
    if total_load >= 150:
        lines.append("ALERT HIGH_LOAD")
    return lines
