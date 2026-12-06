"""Aggregate statistics, consistency spread and recommendations."""

from ranking import bed_distance, log_score
from store import chrono_ideal, max_streak


def isqrt(value):
    if value <= 0:
        return 0
    low = 0
    high = value
    while low < high:
        mid = (low + high + 1) // 2
        if mid * mid <= value:
            low = mid
        else:
            high = mid - 1
    return low


def averages(user):
    count = len(user.logs)
    if count == 0:
        return (0, 0, 0, 0, 0)
    total_dur = 0
    total_q = 0
    total_score = 0
    total_bed = 0
    for log in user.logs:
        total_dur += log.duration()
        total_q += log.quality
        total_score += log_score(user, log)
        total_bed += log.bed
    return (total_dur // count, total_q // count, total_score // count, total_bed // count, count)


def bed_spread(user, mean_bed):
    count = len(user.logs)
    if count == 0:
        return 0
    squares = 0
    for log in user.logs:
        delta = log.bed - mean_bed
        squares += delta * delta
    return isqrt(squares // count)


def best_log(user):
    best = None
    best_score = -1
    for log in user.logs:
        score = log_score(user, log)
        if score > best_score or (score == best_score and best is not None and log.lid < best.lid):
            best = log
            best_score = score
    return best, best_score


def handle_stats(world, toks):
    if len(toks) != 2:
        print("ERR SYNTAX")
        return None
    user = world.find_user(toks[1])
    if user is None:
        print("ERR NOENT")
        return None
    avg_dur, avg_q, avg_score, avg_bed, count = averages(user)
    if count == 0:
        print("STAT %s 0 0 0 0 0 0 -1 0" % user.uid)
        return None
    spread = bed_spread(user, avg_bed)
    streak = max_streak(user)
    best, best_score = best_log(user)
    print("STAT %s %d %d %d %d %d %d %d %d" % (user.uid, count, avg_dur, avg_q,
                                               avg_score, spread, streak,
                                               best.lid, best_score))
    return None


def recommendations(user):
    avg_dur, avg_q, avg_score, avg_bed, count = averages(user)
    if count == 0:
        return [("NODATA", 0)]
    issues = []
    delta = avg_dur - user.target
    if abs(delta) > 60:
        issues.append(("DURATION", delta))
    timing = bed_distance(avg_bed, chrono_ideal(user.chrono))
    if timing > 60:
        issues.append(("BEDTIME", avg_bed))
    total_caf = 0
    total_ex = 0
    for log in user.logs:
        total_caf += log.caffeine
        total_ex += log.exercise
    if total_caf // count > 150:
        issues.append(("CAFFEINE", total_caf // count))
    if total_ex // count < 30:
        issues.append(("EXERCISE", total_ex // count))
    if avg_q < 65:
        issues.append(("QUALITY", avg_q))
    if not issues:
        issues.append(("OPTIMAL", avg_score))
    return issues


def handle_rec(world, toks):
    if len(toks) != 2:
        print("ERR SYNTAX")
        return None
    user = world.find_user(toks[1])
    if user is None:
        print("ERR NOENT")
        return None
    issues = recommendations(user)
    for code, value in issues:
        print("REC %s %s %d" % (user.uid, code, value))
    print("END %d" % len(issues))
    return None
