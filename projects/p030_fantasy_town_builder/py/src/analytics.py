"""Town-wide aggregate statistics and happiness rules."""
import ranking
import store


def clamp(value, low, high):
    if value < low:
        return low
    if value > high:
        return high
    return value


def happiness_value(town):
    bonus = 0
    for item in town.buildings:
        info = store.type_info(item["type"])
        bonus += info["happy"] * item["level"]
    room = store.capacity(town)
    penalty = 0
    if town.population > room:
        penalty = (town.population - room) // 2
    return clamp(50 + bonus - penalty, 0, 100)


def town_stats(town):
    total_score = 0
    total_level = 0
    for item in town.buildings:
        total_score += ranking.score_of(town, item)
        total_level += item["level"]
    count = len(town.buildings)
    average = total_level // count if count > 0 else 0
    quests = 0
    if count >= 3:
        quests += 1
    if town.population >= 20:
        quests += 1
    if town.happiness >= 70:
        quests += 1
    if town.turn >= 10:
        quests += 1
    if town.gold >= 200:
        quests += 1
    return {
        "gold": town.gold,
        "wood": town.wood,
        "mana": town.mana,
        "turn": town.turn,
        "max_turn": town.max_turn,
        "population": town.population,
        "happiness": town.happiness,
        "peak_pop": town.peak_pop,
        "buildings": count,
        "average_level": average,
        "total_score": total_score,
        "top_score": ranking.best_score(town),
        "quests": quests,
    }
