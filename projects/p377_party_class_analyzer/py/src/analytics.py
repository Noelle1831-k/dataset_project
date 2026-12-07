"""Party evaluation and aggregate statistics."""

from parser import ROLE_BONUS
from query import select_by_role
from ranking import class_score


def verdict_for(score):
    if score >= 2500:
        return "ELITE"
    if score >= 1600:
        return "STRONG"
    if score >= 800:
        return "BALANCED"
    if score >= 300:
        return "WEAK"
    return "FRAGILE"


def evaluate(store):
    members = store.party_members()
    count = len(members)
    if count == 0:
        return "EVAL score=0 coverage=0/5 balance=0 verdict=EMPTY"
    roles = set()
    total = 0
    sum_atk = 0
    sum_dfn = 0
    sum_util = 0
    for item in members:
        roles.add(item.role)
        total += class_score(item)
        sum_atk += item.atk
        sum_dfn += item.dfn
        sum_util += item.util
    coverage = len(roles)
    penalty = 0
    if "tank" not in roles:
        penalty += 40
    if "healer" not in roles:
        penalty += 40
    means = [sum_atk // count, sum_dfn // count, sum_util // count]
    spread = max(means) - min(means)
    balance = 1000 - spread * 5
    if balance < 0:
        balance = 0
    score = total + coverage * 50 + balance // 10 - penalty
    if score < 0:
        score = 0
    return "EVAL score=%d coverage=%d/5 balance=%d verdict=%s" % (
        score, coverage, balance, verdict_for(score))


def stats(store):
    items = store.classes
    count = len(items)
    head = "STATS classes=%d party=%d cap=%d" % (count, store.party_size(), store.cap)
    if count == 0:
        return head + " mean_atk=0 mean_def=0 mean_util=0 median_score=0 top_role=NONE"
    sum_atk = 0
    sum_dfn = 0
    sum_util = 0
    scores = []
    for item in items:
        sum_atk += item.atk
        sum_dfn += item.dfn
        sum_util += item.util
        scores.append(class_score(item))
    scores.sort()
    median = scores[(count - 1) // 2]
    best_role = "NONE"
    best_mean = -1
    for role in sorted(ROLE_BONUS.keys()):
        role_items = select_by_role(items, role)
        if not role_items:
            continue
        role_total = 0
        for item in role_items:
            role_total += class_score(item)
        mean = role_total // len(role_items)
        if mean > best_mean:
            best_mean = mean
            best_role = role
    return head + " mean_atk=%d mean_def=%d mean_util=%d median_score=%d top_role=%s" % (
        sum_atk // count, sum_dfn // count, sum_util // count, median, best_role)
