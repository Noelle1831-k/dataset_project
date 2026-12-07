from store import owned_count, owned_sum


def income_of(game):
    total = 0
    for territory in game["terr"]:
        if territory["owner"] == 1:
            total += territory["value"]
    return total


def stats_text(game):
    owned = owned_count(game)
    neutral = game["n"] - owned
    garrison = 0
    for territory in game["terr"]:
        garrison += territory["garrison"]
    values = income_of(game)
    levels = owned_sum(game, "level")
    parts = ["STATS", "owned=" + str(owned), "neutral=" + str(neutral),
             "garrison=" + str(garrison), "gold=" + str(game["gold"]),
             "value=" + str(values), "income=" + str(values), "turn=" + str(game["turn"])]
    return " ".join(parts)


def score_value(game):
    owned = owned_count(game)
    garrison = owned_sum(game, "garrison")
    levels = owned_sum(game, "level")
    return owned * 100 + garrison * 3 + levels * 20 + game["gold"] // 2


def report_line(game):
    return "SCORE " + str(score_value(game))
