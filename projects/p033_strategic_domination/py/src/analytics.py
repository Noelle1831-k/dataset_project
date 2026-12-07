"""Aggregate statistics over the live strategic world."""


def collect_stats(state):
    """Compute integer totals and a floor score mean."""
    owned = 0
    enemy = 0
    troops = 0
    forts = 0
    score_sum = 0
    for province in state.provinces:
        if province.owner == "P":
            owned += 1
        else:
            enemy += 1
        troops += province.garrison
        forts += province.fort
        score_sum += province.score()
    average = score_sum // state.n if state.n > 0 else 0
    return owned, enemy, troops, forts, average


def stats_command(state):
    """Format the canonical STATS response line."""
    if not state.n:
        return "ERR STATE"
    owned, enemy, troops, forts, average = collect_stats(state)
    return "STATS {} {} {} {} {} {} {} {}".format(
        state.turns,
        state.gold,
        state.manpower,
        owned,
        enemy,
        troops,
        forts,
        average,
    )


def force_total(state):
    """Return total garrison strength for compact diagnostics."""
    return sum(province.garrison for province in state.provinces)
