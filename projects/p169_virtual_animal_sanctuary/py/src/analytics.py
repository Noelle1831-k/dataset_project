"""Aggregate integer statistics and the STATS report line."""

import parser
import ranking


def average(total, count):
    if count <= 0:
        return 0
    return total // count


def dominant_zone(state):
    best_zone = "-"
    best_count = 0
    for zone in parser.ZONES:
        count = 0
        for animal in state["animals"]:
            if animal["zone"] == zone:
                count += 1
        if count > best_count:
            best_count = count
            best_zone = zone
    return best_zone


def stats(state, tokens):
    if len(tokens) != 1:
        return "ERR ARGS"
    count = len(state["animals"])
    total_health = 0
    total_age = 0
    total_score = 0
    alerts = 0
    for animal in state["animals"]:
        total_health += animal["health"]
        total_age += animal["age"]
        total_score += ranking.wellness(animal)
        if animal["health"] < 25:
            alerts += 1
    report = (
        "STATS count="
        + str(count)
        + " avg_health="
        + str(average(total_health, count))
        + " avg_age="
        + str(average(total_age, count))
        + " food_left="
        + str(state["food"])
        + " alerts="
        + str(alerts)
        + " released="
        + str(state["released"])
        + " best_zone="
        + dominant_zone(state)
        + " wellness="
        + str(total_score)
    )
    return report
