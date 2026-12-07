from query import deployed_units
from ranking import unit_score


def roster_totals(state):
    power_sum = 0
    armor_sum = 0
    hp_sum = 0
    for unit in state.units:
        power_sum += unit.power
        armor_sum += unit.armor
        hp_sum += unit.hp
    return power_sum, armor_sum, hp_sum


def average_score(state):
    if not state.units:
        return 0
    total = 0
    for unit in state.units:
        total += unit_score(unit)
    return total // len(state.units)


def median_score(state):
    if not state.units:
        return 0
    scores = []
    for unit in state.units:
        scores.append(unit_score(unit))
    scores.sort()
    middle = len(scores) // 2
    if len(scores) % 2 == 1:
        return scores[middle]
    return (scores[middle - 1] + scores[middle]) // 2


def stats_line(state):
    power_sum, armor_sum, hp_sum = roster_totals(state)
    count = len(state.units)
    active = len(deployed_units(state))
    avg = average_score(state)
    med = median_score(state)
    return f"STATS {count} {active} {power_sum} {armor_sum} {hp_sum} {avg} {med}"


def battle(state, enemy_power, enemy_armor, enemy_hp):
    units = deployed_units(state)
    if not units:
        return None
    attack = 0
    defense = 5 * len(units)
    health = 0
    support = 0
    for unit in units:
        attack += unit.power
        defense += unit.armor
        health += unit.hp
        if unit.role == "DPS":
            attack += unit.power // 2
        elif unit.role == "TANK":
            defense += unit.armor // 2
            health += unit.hp // 4
        elif unit.role == "SUPPORT":
            attack += 10
            support += 1
    max_health = health
    rounds = 1
    while enemy_hp > 0 and health > 0:
        damage = attack - enemy_armor
        if damage < 1:
            damage = 1
        enemy_hp -= damage
        if enemy_hp <= 0:
            return True, rounds, health
        incoming = enemy_power - defense
        if incoming < 1:
            incoming = 1
        health -= incoming
        if health <= 0:
            return False, rounds, enemy_hp
        health += support * 8
        if health > max_health:
            health = max_health
        rounds += 1
    return False, rounds, enemy_hp
