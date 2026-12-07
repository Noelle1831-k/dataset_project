"""Aggregate empire statistics and scoring."""

import store


def empire_score(game):
    """Composite deterministic score used by the STATS report."""
    tech_sum = 0
    for level in game.tech.values():
        tech_sum += level
    return (
        game.credits
        + len(game.colonies) * 100
        + store.total_pop(game) * 10
        + tech_sum * 50
        + store.total_power(game) * 20
    )


def peak_power(game):
    """Highest derived attack power among all living ships."""
    best = 0
    for ship in game.ships.values():
        value = store.power(game, ship)
        if value > best:
            best = value
    return best


def stats_line(game):
    """Single-line report with every aggregate counter."""
    if not game.ready:
        return "ERR STATE"
    tech_sum = 0
    for level in game.tech.values():
        tech_sum += level
    return (
        "STATS tick=%d credits=%d fuel=%d ships=%d colonies=%d pop=%d "
        "income=%d tech=%d power=%d score=%d"
        % (
            game.tick,
            game.credits,
            game.fuel,
            len(game.ships),
            len(game.colonies),
            store.total_pop(game),
            store.income(game),
            tech_sum,
            peak_power(game),
            empire_score(game),
        )
    )
