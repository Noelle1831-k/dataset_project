"""Threat ranking with deterministic multi-key tie-breaking."""

from parser import in_range, parse_int


def threat(enemy):
    """Threat score is exact integer hp times attack."""
    return enemy.hp * enemy.atk


def rank_key(enemy):
    """Descending threat, descending hp, ascending id."""
    return (-threat(enemy), -enemy.hp, enemy.eid)


def top_enemies(game, args):
    """TOP <k> ranks the whole arena and prints the strongest k enemies."""
    if len(args) != 1:
        return None, "ARG"
    k = parse_int(args[0])
    if k is None:
        return None, "ARG"
    if not in_range(k, 1, 200):
        return None, "RANGE"
    pool = list(game.enemies)
    pool.sort(key=rank_key)
    shown = pool[:k]
    lines = ["OK TOP k=%d n=%d" % (k, len(shown))]
    position = 1
    for enemy in shown:
        lines.append("R %d id=%s threat=%d hp=%d atk=%d" % (
            position, enemy.eid, threat(enemy), enemy.hp, enemy.atk))
        position += 1
    return lines, None
