"""Wellness scoring and deterministic top-K ranking."""

import parser


def clamp(value, low, high):
    if value < low:
        return low
    if value > high:
        return high
    return value


def wellness(animal):
    base = animal["health"] * 4
    youth = (40 - animal["age"]) * 2
    nutrition = animal["food"]
    if nutrition > 30:
        nutrition = 30
    habitat = (ord(animal["zone"]) - 65) * 5
    return clamp(base + youth + nutrition + habitat, 0, 1000)


def score_all(state):
    ranked = []
    for animal in state["animals"]:
        ranked.append({"animal": animal, "score": wellness(animal)})
    ranked.sort(key=lambda row: (-row["score"], row["animal"]["id"]))
    return ranked


def top(state, tokens):
    if len(tokens) != 2:
        return "ERR ARGS"
    limit = parser.parse_range(tokens[1], 1, 50)
    if limit is None:
        return "ERR RANGE"
    ranked = score_all(state)
    taken = limit
    if taken > len(ranked):
        taken = len(ranked)
    lines = ["TOP " + str(taken)]
    index = 0
    while index < taken:
        row = ranked[index]
        lines.append(
            str(index + 1) + " " + row["animal"]["id"] + " " + str(row["score"])
        )
        index += 1
    return "\n".join(lines)
