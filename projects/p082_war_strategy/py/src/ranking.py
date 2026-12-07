from parser import error


def territory_score(territory):
    return territory["value"] * 2 + territory["garrison"] + territory["level"] * 15


def key_of(entry):
    return (-entry[0], entry[1])


def rank_lines(game, limit):
    if limit is None:
        return [error("BAD_K")]
    if limit <= 0 or limit > 64:
        return [error("BAD_K")]
    scored = []
    for index in range(1, game["n"] + 1):
        territory = game["terr"][index - 1]
        scored.append((territory_score(territory), index))
    ordered = sorted(scored, key=key_of)
    lines = []
    bound = limit
    if bound > len(ordered):
        bound = len(ordered)
    for position in range(bound):
        entry = ordered[position]
        lines.append("RANK " + str(position + 1) + " " + str(entry[1]) + " " + str(entry[0]))
    return lines
