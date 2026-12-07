"""Filtering and listing predicates over the sanctuary population."""

import parser
import ranking


def matches_zone(animal, zone):
    if zone == "*":
        return True
    return animal["zone"] == zone


def collect(state, zone):
    selected = []
    for animal in state["animals"]:
        if matches_zone(animal, zone):
            selected.append(animal)
    selected.sort(key=lambda item: item["id"])
    return selected


def list_animals(state, tokens):
    if len(tokens) != 2:
        return "ERR ARGS"
    zone = tokens[1]
    if zone != "*" and parser.parse_zone(zone) is None:
        return "ERR ZONE"
    selected = collect(state, zone)
    lines = ["LIST " + str(len(selected))]
    for animal in selected:
        score = ranking.wellness(animal)
        lines.append(
            animal["id"]
            + " "
            + animal["species"]
            + " "
            + str(animal["age"])
            + " "
            + str(animal["health"])
            + " "
            + animal["zone"]
            + " "
            + str(score)
        )
    return "\n".join(lines)


def zone_count(state, zone):
    total = 0
    for animal in state["animals"]:
        if animal["zone"] == zone:
            total += 1
    return total


def healthy_count(state, threshold):
    total = 0
    for animal in state["animals"]:
        if animal["health"] >= threshold:
            total += 1
    return total


def population(state):
    return len(state["animals"])
