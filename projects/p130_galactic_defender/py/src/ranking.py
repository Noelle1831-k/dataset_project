"""Deterministic combat ranking with explicit multi-key tie-breaking."""


def ship_score(ship):
    return ship.kills * 1000 + ship.attack * 10 + ship.hull


def rank_ships(state):
    entries = []
    for ship in state.ships:
        if not ship.alive:
            continue
        entries.append({
            "id": ship.id,
            "planet": ship.planet,
            "kills": ship.kills,
            "attack": ship.attack,
            "hull": ship.hull,
            "score": ship_score(ship),
        })
    entries.sort(key=lambda item: (
        -item["kills"], -item["attack"], -item["hull"], item["id"],
    ))
    return entries


def top_ship_ids(state, count):
    ranked = rank_ships(state)
    ids = []
    index = 0
    while index < count and index < len(ranked):
        ids.append(ranked[index]["id"])
        index += 1
    return ids
