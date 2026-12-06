"""Chronotype-aware sleep scoring and deterministic user ranking."""

from parser import parse_int
from store import clamp, chrono_ideal, max_streak


def bed_distance(bed, ideal):
    dist = abs(bed - ideal)
    if dist > 720:
        dist = 1440 - dist
    return dist


def log_score(user, log):
    dev = abs(log.duration() - user.target)
    dur_score = clamp(100 - (dev * 100) // 240, 0, 100)
    timing = bed_distance(log.bed, chrono_ideal(user.chrono))
    tim_score = clamp(100 - (timing * 100) // 180, 0, 100)
    base = (dur_score * 4 + tim_score * 2 + log.quality * 4) // 10
    bonus = min(log.exercise // 16, 10)
    penalty = min(log.caffeine // 20, 15)
    return clamp(base + bonus - penalty, 0, 100)


def user_average(user):
    if len(user.logs) == 0:
        return 0
    total = 0
    for log in user.logs:
        total += log_score(user, log)
    return total // len(user.logs)


def ranked_users(world):
    users = [user for user in world.users.values() if len(user.logs) > 0]
    users.sort(key=lambda user: user.uid)
    users.sort(key=lambda user: (user_average(user), max_streak(user)), reverse=True)
    return users


def handle_rank(world, toks):
    if len(toks) != 2:
        print("ERR SYNTAX")
        return None
    limit = parse_int(toks[1])
    if limit is None:
        print("ERR SYNTAX")
        return None
    if limit < 1 or limit > 50:
        print("ERR DOMAIN")
        return None
    users = ranked_users(world)
    shown = 0
    while shown < len(users) and shown < limit:
        user = users[shown]
        print("RANK %d %s %d %d" % (shown + 1, user.uid,
                                    user_average(user), len(user.logs)))
        shown += 1
    print("END %d" % shown)
    return None
