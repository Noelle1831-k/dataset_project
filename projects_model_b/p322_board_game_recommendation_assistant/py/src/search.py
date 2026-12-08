"""Eligibility predicates, integer scoring and ranked search."""
MAX_SCORE = 10000


def eligible(game, pref):
    return game.min_players <= pref.players <= game.max_players and game.minutes <= pref.minutes


def theme_affinity(game, pref):
    """Award at most 1500 points for requested-theme overlap."""
    if not pref.themes:
        return 1000
    hits = sum(1 for theme in pref.themes if theme in game.themes)
    return min(1500, 500 * hits)


def score(game, pref):
    duration_fit = 2500 * min(pref.minutes, game.minutes) // max(pref.minutes, game.minutes)
    complexity_fit = 2000 - 300 * abs(game.complexity - pref.complexity)
    theme_fit = theme_affinity(game, pref)
    return min(MAX_SCORE, 2000 + duration_fit + complexity_fit + theme_fit + 20 * game.rating)


def matching(games, pref):
    return [game for game in games if eligible(game, pref)]


def rank(games, pref, top):
    scored = [(game, score(game, pref)) for game in matching(games, pref)]
    scored.sort(key=lambda pair: (-pair[1], -pair[0].rating, pair[0].name, pair[0].id))
    return scored[:top]
