"""Predicate scans, deterministic ordering, and top-K selection."""
from lexer import SKILLS


def score_of(member, skill):
    """Read one competency score using the canonical skill order."""
    return member.skills[SKILLS.index(skill)]


def ranked(members, skill):
    """Sort by score descending, then member ID ascending."""
    return sorted(members, key=lambda member: (-score_of(member, skill), member.member_id))


def in_range(members, skill, low, high):
    """Select inclusive-bound matches without mutating source entities."""
    result = []
    for member in members:
        score = score_of(member, skill)
        if score >= low and score <= high:
            result.append(member)
    return ranked(result, skill)


def format_filter(skill, members, low, high):
    """Render a stable filter result with a count header."""
    selected = in_range(members, skill, low, high)
    lines = [f"FILTER skill={skill} count={len(selected)}"]
    for member in selected:
        lines.append(f"MEMBER id={member.member_id} score={score_of(member, skill)}")
    return lines


def format_leaderboard(skill, members, limit):
    """Render only the requested prefix of the ranked population."""
    ordered = ranked(members, skill)
    top = ordered[:limit]
    lines = [f"LEADERBOARD skill={skill} entries={len(top)}"]
    position = 1
    for member in top:
        lines.append(f"RANK pos={position} id={member.member_id} score={score_of(member, skill)}")
        position += 1
    return lines
