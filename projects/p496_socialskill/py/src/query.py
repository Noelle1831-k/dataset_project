"""Read-only queries: global stats, per-skill report, per-user progress."""

from parser import clamp_range, has_args, is_ident, parse_int, skill_index, skill_name
from analytics import avg_of, global_stats_line, skill_line, user_line


def query_skill(state, skill):
    attempts = 0
    points = 0
    score_sum = 0
    for user in state.users:
        slot = user.skills[skill]
        attempts += slot["attempts"]
        points += slot["points"]
        score_sum += slot["score_sum"]
    return skill_line(skill_name(skill), attempts, points, score_sum)


def query_user(state, uid):
    user = state.find_user(uid)
    if user is None:
        return ["ERR UNKNOWN_USER"]
    return [user_line(user)]


def query_command(state, args):
    if len(args) == 1:
        if args[0] == "STATS":
            return [global_stats_line(state)]
        return ["ERR ARGS"]
    if len(args) == 2:
        if args[0] == "SKILL":
            skill = skill_index(args[1])
            if skill < 0:
                return ["ERR SKILL"]
            return [query_skill(state, skill)]
        if args[0] == "USER":
            if not is_ident(args[1]):
                return ["ERR ID"]
            return query_user(state, args[1])
    return ["ERR ARGS"]


def scan_users(state, min_points):
    found = []
    for user in state.users:
        if user.points >= min_points and user.attempts > 0:
            found.append(user.uid)
    return found
