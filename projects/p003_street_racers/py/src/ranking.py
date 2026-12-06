"""Deterministic multi-key ordering for the live race leaderboard."""


def sort_key(car):
    if car.busted:
        return (2, car.cid, 0, 0)
    if car.finished:
        return (0, car.order, 0, 0)
    return (1, -car.pos, car.heat, car.cid)


def ordered(race, limit):
    roster = sorted(race.cars, key=sort_key)
    if limit is not None and limit < len(roster):
        roster = roster[:limit]
    return roster


def handle_rank(race, parts):
    if not race.initialized:
        return [], "ERR STATE"
    limit = None
    if len(parts) == 2:
        text = parts[1]
        if not text or len(text) > 2:
            return [], "ERR ARG"
        for ch in text:
            if ch < "0" or ch > "9":
                return [], "ERR ARG"
        limit = int(text)
        if limit < 1 or limit > 32:
            return [], "ERR ARG"
    elif len(parts) != 1:
        return [], "ERR ARG"
    roster = ordered(race, limit)
    lines = ["RANK %d" % len(roster)]
    rank = 1
    for car in roster:
        line = "CAR %d %d %s %d %d %d %s" % (
            rank, car.cid, car.name, car.pos, car.heat, car.fuel, car.status())
        lines.append(line)
        rank += 1
    return lines, None
