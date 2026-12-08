"""Predicate filtering, multi-key ordering and top-K leaderboards."""

import domain

SORT_KEYS = ("score", "rarity", "gen")
ORDERS = ("asc", "desc")


def _primary(creature, score_value, sort_key):
    """Numeric primary sort value for a creature."""
    if sort_key == "rarity":
        return domain.rarity(creature)
    if sort_key == "gen":
        return creature.gen
    return score_value


def select(creatures, species=None, cid=None, min_score=None, max_score=None,
           sort_key="score", descending=True, limit=0):
    """Filter the population, order it deterministically and cap the result."""
    rows = []
    for creature in creatures:
        value = domain.score(creature)
        if cid is not None and creature.cid != cid:
            continue
        if species is not None and creature.species != species:
            continue
        if min_score is not None and value < min_score:
            continue
        if max_score is not None and value > max_score:
            continue
        rows.append((value, creature))
    keyed = []
    for value, creature in rows:
        primary = _primary(creature, value, sort_key)
        if descending:
            primary = -primary
        keyed.append((primary, creature.name, creature.cid, creature, value))
    keyed.sort(key=lambda row: (row[0], row[1], row[2]))
    if limit > 0:
        keyed = keyed[:limit]
    return [(row[3], row[4]) for row in keyed]


def leaderboard(creatures, k):
    """Top-K ranking: score descending, then name, then id ascending."""
    keyed = [(-domain.score(c), c.name, c.cid, c) for c in creatures]
    keyed.sort(key=lambda row: (row[0], row[1], row[2]))
    return [(row[3], -row[0]) for row in keyed[:k]]


def format_filter(rows):
    """Render matched creatures plus the trailing match counter."""
    lines = [domain.describe(creature) for creature, _ in rows]
    lines.append("FILTER matched=%d" % len(rows))
    return lines


def format_leaderboard(rows):
    """Render ranked rows as stable RANK lines with a closing count."""
    lines = []
    position = 1
    for creature, value in rows:
        lines.append("RANK pos=%d id=%s score=%d" % (position, creature.cid, value))
        position += 1
    lines.append("LEADERBOARD count=%d" % len(rows))
    return lines
