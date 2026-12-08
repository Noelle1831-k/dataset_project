"""Catalog rollups and canonical output rendering."""


def collect_stats(games):
    count = len(games)
    if count == 0:
        return {"total": 0, "theme_count": 0, "avg_min_players": 0, "avg_max_players": 0,
                "avg_minutes": 0, "median_minutes": 0, "avg_complexity_x100": 0,
                "avg_rating_x100": 0, "max_complexity": 0}
    ordered = sorted(game.minutes for game in games)
    middle = count // 2
    median = ordered[middle] if count % 2 else (ordered[middle - 1] + ordered[middle]) // 2
    themes = set()
    for game in games:
        themes.update(game.themes)
    return {
        "total": count,
        "theme_count": len(themes),
        "avg_min_players": sum(game.min_players for game in games) // count,
        "avg_max_players": sum(game.max_players for game in games) // count,
        "avg_minutes": sum(game.minutes for game in games) // count,
        "median_minutes": median,
        "avg_complexity_x100": sum(game.complexity for game in games) * 100 // count,
        "avg_rating_x100": sum(game.rating for game in games) * 100 // count,
        "max_complexity": max(game.complexity for game in games),
    }


def render_stats(stats):
    keys = ("total", "theme_count", "avg_min_players", "avg_max_players", "avg_minutes",
            "median_minutes", "avg_complexity_x100", "avg_rating_x100", "max_complexity")
    return "OK STATS " + " ".join(f"{key}={stats[key]}" for key in keys)


def render_themes(themes):
    return ",".join(themes) if themes else "-"


def render_pref(pref):
    return "OK PREF players={} minutes={} complexity={} themes={} top={}".format(
        pref.players, pref.minutes, pref.complexity, render_themes(pref.themes), pref.top)


def render_game(rank_number, game, score):
    return ("GAME rank={} id={} name={} score={} players={}-{} minutes={} complexity={} "
            "themes={} rating={}").format(rank_number, game.id, game.name, score, game.min_players,
                                           game.max_players, game.minutes, game.complexity,
                                           render_themes(game.themes), game.rating)
