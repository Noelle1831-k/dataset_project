"""Predicate filtering, range scanning and multi-key leaderboards."""
from domain import DomainError, SKILLS
from lexer import decode_int, decode_skill, require_arity


def rank_key(session):
    """Total order: score descending, then session id ascending."""
    return (-session.score, session.sid)


def decode_filter(tokens):
    """Decode FILTER <skill|any> <minMinutes> <minScore>."""
    require_arity(tokens, 4)
    if tokens[1] == "any":
        skill = "any"
    else:
        skill = decode_skill(tokens[1], SKILLS)
    min_minutes = decode_int(tokens[2], 0, 100000)
    min_score = decode_int(tokens[3], 0, 10000)
    return skill, min_minutes, min_score


def filter_sessions(registry, skill, min_minutes, min_score):
    """Scan all sessions, apply predicates, then emit a ranked COUNT block."""
    rows = []
    for session in registry.all():
        if skill != "any" and session.skill != skill:
            continue
        if session.minutes < min_minutes:
            continue
        if session.score < min_score:
            continue
        rows.append(session)
    rows.sort(key=rank_key)
    lines = ["COUNT {}".format(len(rows))]
    for session in rows:
        lines.append(session.row())
    return lines


def leaderboard(registry, k):
    """Top-K projection using the shared rank key and 1-based positions."""
    items = registry.all()
    if not items:
        raise DomainError("EMPTY")
    items.sort(key=rank_key)
    lines = []
    for position, session in enumerate(items[:k], 1):
        lines.append("RANK {} id={} score={} lang={}".format(
            position, session.sid, session.score, session.lang))
    return lines
