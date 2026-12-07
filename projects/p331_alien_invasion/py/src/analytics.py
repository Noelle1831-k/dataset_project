"""Integer-only aggregate statistics and report formatting."""

from store import active_count


def mean_distance(aliens):
    if not aliens:
        return 0
    total = 0
    for alien in aliens:
        total += alien.distance
    return total // len(aliens)


def median_distance(aliens):
    if not aliens:
        return 0
    values = sorted(alien.distance for alien in aliens)
    middle = len(values) // 2
    if len(values) % 2 == 1:
        return values[middle]
    return (values[middle - 1] + values[middle]) // 2


def build_stats(game):
    count = active_count(game)
    mean = mean_distance(game.aliens)
    median = median_distance(game.aliens)
    return (
        "STATS active=%d kills=%d breaches=%d base=%d energy=%d ammo=%d "
        "score=%d mean=%d median=%d"
        % (count, game.kills, game.breaches, game.base, game.energy,
           game.ammo, game.score, mean, median)
    )
