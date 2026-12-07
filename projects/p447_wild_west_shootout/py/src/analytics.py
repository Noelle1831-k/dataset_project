"""Aggregate town statistics and report formatting."""

from query import living, role_counts, total_hp


def average_hp(game):
    alive = living(game)
    if not alive:
        return 0
    return total_hp(game) // len(alive)


def top_score(game):
    best = 0
    first = True
    for fighter in living(game):
        if first or fighter.score > best:
            best = fighter.score
            first = False
    return best


def stats_line(game):
    alive = len(living(game))
    cowboys, outlaws, civilians = role_counts(game)
    fields = [
        "STATS",
        str(alive),
        str(cowboys),
        str(outlaws),
        str(civilians),
        str(game.shots),
        str(game.hits),
        str(game.misses),
        str(game.kills),
        str(game.civilian_hits),
        str(average_hp(game)),
        str(top_score(game)),
    ]
    return " ".join(fields)
