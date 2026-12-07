"""Global aggregates, median troop strength and formatted statistics."""

from ranking import score_line


def median(values):
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def global_stats(game):
    troops = 0
    income = 0
    gold = 0
    for region in game["regions"]:
        troops += region["troops"]
        income += region["income"]
    for faction in game["factions"]:
        gold += faction["gold"]
    strongest = game["regions"][0]
    for region in game["regions"]:
        if region["troops"] > strongest["troops"]:
            strongest = region
        elif region["troops"] == strongest["troops"] and region["id"] < strongest["id"]:
            strongest = region
    owner_counts = []
    for faction in game["factions"]:
        owner_counts.append(faction["name"] + ":" + str(faction["territories"]))
    return ("STATS turn=" + str(game["turn"]) + " regions=" + str(len(game["regions"])) +
            " owned=" + ",".join(owner_counts) + " troops_total=" + str(troops) +
            " income_total=" + str(income) + " gold_total=" + str(gold) +
            " median_troops=" + str(median([r["troops"] for r in game["regions"]])) +
            " strongest=" + strongest["name"])


def evaluation_line(game, owner):
    return score_line(game, owner)


def report_lines(game, owner):
    return [evaluation_line(game, owner)]
