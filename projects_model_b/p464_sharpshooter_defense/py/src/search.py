"""Predicate filtering, deterministic multi-key ordering and top-K ranking."""


def _sniper_key(sniper, sort_key):
    if sort_key == "id":
        return (sniper.ident,)
    if sort_key == "score":
        return (-sniper.score, sniper.ident)
    if sort_key == "kills":
        return (-sniper.kills, sniper.ident)
    return (-sniper.ammo, sniper.ident)


def _enemy_key(enemy, sort_key):
    if sort_key == "id":
        return (enemy.ident,)
    if sort_key == "hp":
        return (-enemy.hp, enemy.ident)
    if sort_key == "progress":
        return (-enemy.progress, enemy.ident)
    return (-enemy.lane, enemy.ident)


def filter_snipers(registry, lane, minimum, sort_key, limit):
    """Scan the defender index, apply lane/score predicates and order rows."""
    rows = []
    for sniper in registry.snipers.values():
        if lane != 0 and sniper.lane != lane:
            continue
        if sniper.score < minimum:
            continue
        rows.append(sniper)
    rows.sort(key=lambda item: _sniper_key(item, sort_key))
    return rows[:limit]


def filter_enemies(registry, lane, minimum, sort_key, limit):
    """Scan live intruders with lane, hp and multi-key sort constraints."""
    rows = []
    for enemy in registry.active_enemies():
        if lane != 0 and enemy.lane != lane:
            continue
        if enemy.hp < minimum:
            continue
        rows.append(enemy)
    rows.sort(key=lambda item: _enemy_key(item, sort_key))
    return rows[:limit]


def rank_snipers(registry, limit):
    """Produce the canonical score/kills/id leaderboard slice."""
    rows = list(registry.snipers.values())
    rows.sort(key=lambda item: (-item.score, -item.kills, item.ident))
    return rows[:limit]
