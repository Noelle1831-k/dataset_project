MAX_TERRITORIES = 64
HISTORY_LIMIT = 64


def make_territory(index):
    return {"owner": 0, "garrison": 0, "level": 0, "value": 10 + (index * 7) % 20}


def init_game(count, gold):
    territories = []
    for index in range(1, count + 1):
        territories.append(make_territory(index))
    capital = territories[0]
    capital["owner"] = 1
    capital["garrison"] = 20
    capital["value"] = 30
    return {"n": count, "gold": gold, "turn": 0, "terr": territories, "history": []}


def valid_tid(game, tid):
    if tid is None:
        return False
    return 1 <= tid <= game["n"]


def adjacent(game, left, right):
    if left == right:
        return False
    if abs(left - right) == 1:
        return True
    if game["n"] <= 2:
        return False
    return (left == 1 and right == game["n"]) or (right == 1 and left == game["n"])


def snapshot(game):
    cells = []
    for territory in game["terr"]:
        cells.append((territory["owner"], territory["garrison"], territory["level"], territory["value"]))
    return (game["gold"], game["turn"], cells)


def restore(game, saved):
    game["gold"] = saved[0]
    game["turn"] = saved[1]
    cells = saved[2]
    for index in range(len(cells)):
        territory = game["terr"][index]
        cell = cells[index]
        territory["owner"] = cell[0]
        territory["garrison"] = cell[1]
        territory["level"] = cell[2]
        territory["value"] = cell[3]


def owned_count(game):
    total = 0
    for territory in game["terr"]:
        if territory["owner"] == 1:
            total += 1
    return total


def owned_sum(game, field):
    total = 0
    for territory in game["terr"]:
        if territory["owner"] == 1:
            total += territory[field]
    return total
