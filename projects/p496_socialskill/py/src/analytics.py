"""Integer-only formatting helpers shared by the query layer."""


def avg_of(total, count):
    if count <= 0:
        return 0
    return total // count


def met_flag(user):
    if user.goal > 0 and user.points >= user.goal:
        return 1
    return 0


def user_line(user):
    return "USER %s level=%d attempts=%d points=%d avg=%d best=%d goal=%d met=%d" % (
        user.uid, user.level, user.attempts, user.points,
        avg_of(user.score_sum, user.attempts), user.best, user.goal, met_flag(user))


def skill_line(name, attempts, points, score_sum):
    return "SKILL %s attempts=%d points=%d avg=%d" % (
        name, attempts, points, avg_of(score_sum, attempts))


def global_stats_line(state):
    points = state.total_points()
    return "STATS users=%d exercises=%d logs=%d points=%d avg=%d" % (
        len(state.users), len(state.exercises), len(state.logs),
        points, avg_of(points, len(state.logs)))


def rank_line(pos, user, slot):
    return "RANK %d %s points=%d attempts=%d avg=%d" % (
        pos, user.uid, slot["points"], slot["attempts"],
        avg_of(slot["score_sum"], slot["attempts"]))
