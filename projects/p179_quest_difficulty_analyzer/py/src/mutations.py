"""Create, update, and delete transitions for quest records."""

from parser import (ERR_DUP, ERR_FULL, ERR_MISS, ERR_RANGE)
from store import Quest, quest_score, quest_grade, valid_values


def add_quest(roster, undo, qid, enemy, skill, time):
    """Insert a new quest and record the inverse operation."""
    if roster.full():
        return (ERR_FULL, None)
    if roster.find(qid) is not None:
        return (ERR_DUP, None)
    if not valid_values(enemy, skill, time):
        return (ERR_RANGE, None)
    quest = Quest(qid, enemy, skill, time)
    undo.record("ADD", quest)
    roster.insert(quest)
    return ("OK", quest)


def update_quest(roster, undo, qid, enemy, skill, time):
    """Replace a quest's parameters while retaining its identifier."""
    quest = roster.find(qid)
    if quest is None:
        return (ERR_MISS, None)
    if not valid_values(enemy, skill, time):
        return (ERR_RANGE, None)
    undo.record("UPDATE", quest)
    changed = Quest(qid, enemy, skill, time)
    roster.insert(changed)
    return ("OK", changed)


def delete_quest(roster, undo, qid):
    """Remove a quest after storing a detached copy for UNDO."""
    quest = roster.find(qid)
    if quest is None:
        return (ERR_MISS, None)
    undo.record("DEL", quest)
    roster.erase(qid)
    return ("OK", quest)


def add_result(qid, quest):
    return "OK ADD %s %d %s" % (qid, quest_score(quest), quest_grade(quest_score(quest)))


def update_result(qid, quest):
    return "OK UPDATE %s %d %s" % (qid, quest_score(quest), quest_grade(quest_score(quest)))
