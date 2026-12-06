"""Deterministic multi-key quest ranking and TOP rendering."""

from query import filtered
from store import quest_grade, quest_score


def order_key(quest):
    """Primary score descending, identifier ascending for stable ties."""
    return (-quest_score(quest), quest.qid)


def ranked(roster, width, grade):
    """Return the filtered ranking limited to the requested width."""
    candidates = filtered(roster, grade)
    candidates.sort(key=order_key)
    return candidates[:width]


def top_lines(roster, width, grade):
    """Build the complete multi-line TOP response, header included."""
    selected = ranked(roster, width, grade)
    lines = ["TOP %d" % len(selected)]
    rank = 1
    for quest in selected:
        score = quest_score(quest)
        lines.append("%d %s %d %s" % (
            rank, quest.qid, score, quest_grade(score)))
        rank += 1
    return lines
