"""Deterministic multi-key ranking for skill difficulty reports."""

import analytics


def rank_key(skill):
    """Primary key is descending score; the unique id resolves every tie."""
    return (-analytics.difficulty(skill), skill.skill_id, skill.name)


def top_skills(store, limit):
    """Return at most limit records ordered by difficulty then identifier."""
    ordered = list(store.values())
    ordered.sort(key=rank_key)
    if limit < len(ordered):
        return ordered[:limit]
    return ordered


def position_rows(store, limit):
    """Attach one-based positions to the selected ranking rows."""
    rows = []
    chosen = top_skills(store, limit)
    position = 1
    for skill in chosen:
        score = analytics.difficulty(skill)
        rows.append((position, skill, score, analytics.tier_for(score)))
        position += 1
    return rows
