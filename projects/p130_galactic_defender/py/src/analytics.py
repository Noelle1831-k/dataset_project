"""Aggregate fleet statistics and deterministic best-planet selection."""


def median_attack(values):
    if not values:
        return 0
    data = sorted(values)
    middle = len(data) // 2
    if len(data) % 2 == 1:
        return data[middle]
    return (data[middle - 1] + data[middle]) // 2


def compute_stats(state):
    ships = len(state.ships)
    alive = 0
    total_attack = 0
    total_hull = 0
    total_fuel = 0
    total_kills = 0
    attacks = []
    planet_scores = [0] * (state.planet_count + 1)
    for ship in state.ships:
        if not ship.alive:
            continue
        alive += 1
        total_attack += ship.attack
        total_hull += ship.hull
        total_fuel += ship.fuel
        total_kills += ship.kills
        attacks.append(ship.attack)
        planet_scores[ship.planet] += ship.attack
    mean_attack = 0
    if alive > 0:
        mean_attack = total_attack // alive
    best_planet = 0
    best_score = 0
    planet = 1
    while planet <= state.planet_count:
        if planet_scores[planet] > best_score:
            best_score = planet_scores[planet]
            best_planet = planet
        planet += 1
    return {
        "ships": ships,
        "alive": alive,
        "total_attack": total_attack,
        "total_hull": total_hull,
        "total_fuel": total_fuel,
        "kills": total_kills,
        "mean_attack": mean_attack,
        "median_attack": median_attack(attacks),
        "best_planet": best_planet,
        "best_score": best_score,
    }
