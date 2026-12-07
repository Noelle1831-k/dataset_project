"""Deterministic difficulty scoring, grade bands and ranking order."""

import parser

GRADES = ["TRIVIAL", "EASY", "NORMAL", "HARD", "BRUTAL"]
THRESHOLDS = [20, 40, 60, 80]


def compute_difficulty(enemy, skills, time_limit):
    """Exact integer difficulty formula shared by every language port."""
    risk = enemy * 3 + skills * 7
    slack = time_limit - 100
    if slack >= 0:
        penalty = 0
    else:
        penalty = (-slack) * 2
    raw = risk + penalty
    return (raw + 5) // 10


def grade_of(difficulty):
    index = 0
    while index < len(THRESHOLDS):
        if difficulty < THRESHOLDS[index]:
            return GRADES[index]
        index += 1
    return GRADES[len(GRADES) - 1]


def grade_index(name):
    index = 0
    for grade in GRADES:
        if grade == name:
            return index
        index += 1
    return -1


def rank(entries, limit):
    """Sort by difficulty descending then id ascending, then truncate."""
    ordered = sorted(entries, key=lambda entry: (-entry[0], entry[1].qid))
    if len(ordered) > limit:
        return ordered[:limit]
    return ordered


def cmd_rate(store, args):
    if len(args) != 1:
        print("ERR BAD_ARGS")
        return
    quest = store.find_active(args[0])
    if quest is None:
        print("ERR NO_ENTRY")
        return
    difficulty = compute_difficulty(quest.enemy, quest.skills, quest.time_limit)
    print("RATE %s %d %s" % (quest.qid, difficulty, grade_of(difficulty)))
