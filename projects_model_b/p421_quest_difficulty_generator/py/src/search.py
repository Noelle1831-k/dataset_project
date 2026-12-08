"""Predicate filtering, deterministic sorting, and filter rendering."""
from domain import GRADES
from lexer import LexError, integer_field, require_keys


def select_quests(repository, fields):
    """Validate filter fields and return descending-score matches."""
    require_keys(fields, ("tier", "min_score", "max_score", "grade"))
    tier = integer_field(fields, "tier", 1, 5, None)
    minimum = integer_field(fields, "min_score", 0, 9999, None)
    maximum = integer_field(fields, "max_score", 0, 9999, None)
    grade = fields.get("grade")
    if grade is not None and grade not in GRADES:
        raise LexError("BAD_ARG")
    if minimum is not None and maximum is not None and minimum > maximum:
        raise LexError("BAD_ARG")
    matches = []
    for quest in repository.all():
        if tier is not None and quest.tier != tier:
            continue
        if minimum is not None and quest.score < minimum:
            continue
        if maximum is not None and quest.score > maximum:
            continue
        if grade is not None and quest.grade != grade:
            continue
        matches.append(quest)
    matches.sort(key=lambda quest: (-quest.score, quest.qid))
    return matches


def render_filter(repository, fields):
    """Render a filter response header followed by canonical quest rows."""
    matches = select_quests(repository, fields)
    lines = [f"OK FILTER count={len(matches)}"]
    for quest in matches:
        lines.append(
            f"QUEST id={quest.qid} score={quest.score} "
            f"grade={quest.grade} tier={quest.tier}"
        )
    return lines
