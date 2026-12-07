"""Integer-only aggregate statistics and player state summaries."""


def total_hp(game):
    total = 0
    for enemy in game.enemies:
        total = total + enemy.hp
    return total


def total_atk(game):
    total = 0
    for enemy in game.enemies:
        total = total + enemy.atk
    return total


def max_threat(game):
    peak = 0
    for enemy in game.enemies:
        value = enemy.hp * enemy.atk
        if value > peak:
            peak = value
    return peak


def median_hp(game):
    """Lower-middle integer median; even counts average the two middles."""
    values = []
    for enemy in game.enemies:
        values.append(enemy.hp)
    values.sort()
    count = len(values)
    if count == 0:
        return 0
    middle = count // 2
    if count % 2 == 1:
        return values[middle]
    return (values[middle - 1] + values[middle]) // 2


def weapon_total(game):
    total = 0
    for level in game.weapons.values():
        total = total + level
    return total


def state_lines(game, depth):
    line = ("OK STATE wave=%d max_waves=%d hp=%d atk=%d score=%d coins=%d "
            "enemies=%d mode=%s undo=%d" % (
                game.wave, game.max_waves, game.hp, game.atk, game.score,
                game.coins, len(game.enemies), game.mode(), depth))
    return [line]


def stats_lines(game, depth):
    count = len(game.enemies)
    hp_total = total_hp(game)
    atk_total = total_atk(game)
    mean = 0
    if count > 0:
        mean = hp_total // count
    line = ("OK STATS n=%d total_hp=%d total_atk=%d mean_hp=%d median_hp=%d "
            "max_threat=%d score=%d coins=%d weapons=%d undo=%d" % (
                count, hp_total, atk_total, mean, median_hp(game),
                max_threat(game), game.score, game.coins,
                weapon_total(game), depth))
    return [line]
