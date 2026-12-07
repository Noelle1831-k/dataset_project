"""Filtering, range scans, chamber lookups and textual query predicates."""


def chamber_at(state, pos):
    if pos < 1 or pos > state.n:
        return -1
    return pos - 1


def trap_damage(state, pos, defense):
    idx = chamber_at(state, pos)
    if idx < 0:
        return 0
    raw = state.danger[idx] - defense
    if raw <= 0:
        return 0
    return (raw + 1) // 2


def danger_sum(state):
    total = 0
    for value in state.danger:
        total += value
    return total


def median_danger(state):
    if state.n < 1:
        return 0
    ordered = sorted(state.danger)
    return ordered[(state.n - 1) // 2]


def rank_candidates(state):
    heroes = []
    for hero in state.heroes:
        heroes.append(hero)
    return heroes


def alive_count(state):
    count = 0
    for hero in state.heroes:
        if hero["alive"]:
            count += 1
    return count


def top_hero_id(state):
    best = None
    for hero in state.heroes:
        if best is None:
            best = hero
            continue
        if hero["score"] > best["score"]:
            best = hero
        elif hero["score"] == best["score"] and hero["id"] < best["id"]:
            best = hero
    if best is None:
        return 0
    return best["id"]

