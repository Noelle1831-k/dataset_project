"""Deterministic threat ranking with explicit tie-breaking."""

from store import sorted_entities


def threat_score(entity):
    """Integer danger value used by RANK and aggregate statistics."""
    return entity.hp * entity.atk + entity.gold


def rank_key(entity):
    """Primary score descending, then entity ID ascending."""
    return (-threat_score(entity), entity.id)


def top_monsters(game, amount):
    """Return formatted top-K lines for living monsters."""
    living = sorted_entities(game, "M", True)
    ordered = sorted(living, key=rank_key)[:amount]
    lines = []
    position = 1
    for monster in ordered:
        lines.append("RANK %d %s %d" % (
            position, monster.id, threat_score(monster)))
        position += 1
    lines.append("END %d" % len(ordered))
    return lines
