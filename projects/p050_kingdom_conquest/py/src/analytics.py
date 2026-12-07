"""Aggregate statistics and integer mean/median over free targets."""


def free_defenses(kingdom):
    values = []
    for target in kingdom.targets:
        if not target["conquered"]:
            values.append(target["defense"])
    return values


def mean_defense(values):
    if not values:
        return 0
    total = 0
    for value in values:
        total += value
    return total // len(values)


def median_defense(values):
    if not values:
        return 0
    ordered = sorted(values)
    index = (len(ordered) - 1) // 2
    return ordered[index]


def stats(kingdom):
    values = free_defenses(kingdom)
    line = "STATS tick=%d buildings=%d army=%d power=%d defense=%d" % (
        kingdom.tick,
        kingdom.building_total(),
        kingdom.army_total(),
        kingdom.combat_power(),
        kingdom.wall_defense(),
    )
    line += " gold=%d food=%d wood=%d conquered=%d mean_def=%d median_def=%d" % (
        kingdom.gold,
        kingdom.food,
        kingdom.wood,
        kingdom.conquered_total(),
        mean_defense(values),
        median_defense(values),
    )
    return [line]
