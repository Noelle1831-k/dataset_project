"""Aggregate fleet statistics with integer-only mean and median."""

from parser import err
from store import alive_enemies


def median_hp(values):
    if len(values) == 0:
        return 0
    ordered = sorted(values)
    mid = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[mid]
    return (ordered[mid - 1] + ordered[mid]) // 2


def handle_stats(game, tokens):
    if len(tokens) != 1:
        return [err("ARGS")]
    alive = alive_enemies(game)
    count = len(alive)
    total = 0
    hps = []
    for enemy in alive:
        total += enemy["hp"]
        hps.append(enemy["hp"])
    mean = 0
    if count > 0:
        mean = total // count
    median = median_hp(hps)
    destroyed = len(game.enemies) - count
    return [f"OK STATS level={game.level} alive={count} destroyed={destroyed} "
            f"shots={game.shots} kills={game.kills} credits={game.credits} "
            f"hp={game.hp} maxhp={game.max_hp} meanhp={mean} medhp={median}"]
