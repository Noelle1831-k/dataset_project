"""Aggregate statistics and histogram report formatting."""

import ranking


def summarize(store):
    quests = store.active()
    difficulties = []
    histogram = {}
    for grade in ranking.GRADES:
        histogram[grade] = 0
    for quest in quests:
        difficulty = ranking.compute_difficulty(quest.enemy, quest.skills, quest.time_limit)
        difficulties.append(difficulty)
        grade = ranking.grade_of(difficulty)
        histogram[grade] += 1
    difficulties.sort()
    count = len(difficulties)
    total = 0
    for value in difficulties:
        total += value
    if count > 0:
        mean = total // count
        median = difficulties[(count - 1) // 2]
        high = difficulties[-1]
        low = difficulties[0]
    else:
        mean = 0
        median = 0
        high = 0
        low = 0
    return count, total, mean, median, high, low, histogram


def cmd_stats(store, args):
    if len(args) != 0:
        print("ERR BAD_ARGS")
        return
    count, total, mean, median, high, low, histogram = summarize(store)
    print("STATS %d %d %d %d %d %d" % (count, total, mean, median, high, low))
    for grade in ranking.GRADES:
        print("HIST %s %d" % (grade, histogram[grade]))
