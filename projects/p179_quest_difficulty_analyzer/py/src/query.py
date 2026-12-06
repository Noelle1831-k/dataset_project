"""Entity lookup, grade predicates, and rate formatting."""

from store import quest_grade, quest_score
from parser import ERR_MISS


def rate_quest(roster, qid):
    """Find a quest and return its protocol rendering."""
    quest = roster.find(qid)
    if quest is None:
        return ERR_MISS
    score = quest_score(quest)
    grade = quest_grade(score)
    return "RATE %s %d %s %d %d %d" % (
        quest.qid, score, grade, quest.enemy, quest.skill, quest.time)


def grade_matches(quest, grade):
    """Apply the optional ALL wildcard before exact grade comparison."""
    if grade == "ALL":
        return True
    return quest_grade(quest_score(quest)) == grade


def filtered(roster, grade):
    """Collect matching quests in identifier order as a stable base list."""
    result = []
    for quest in roster.snapshot():
        if grade_matches(quest, grade):
            result.append(quest)
    return result


def find_any(roster, qid):
    quest = roster.find(qid)
    if quest is None:
        return None
    return quest.clone()
