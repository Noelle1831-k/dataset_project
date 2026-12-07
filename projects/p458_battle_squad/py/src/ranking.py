from query import filtered_units

ROLE_BONUS = {"TANK": 10, "DPS": 25, "SUPPORT": 20}


def unit_score(unit):
    bonus = ROLE_BONUS[unit.role]
    return 3 * unit.power + 2 * unit.armor + unit.hp // 10 + bonus


def rank_units(state, limit, role, min_power):
    units = filtered_units(state, role, min_power)
    units.sort(key=lambda unit: (-unit_score(unit), unit.uid))
    rows = []
    for index in range(len(units)):
        if index >= limit:
            break
        rows.append(units[index])
    return rows


def rank_rows(state, limit, role, min_power):
    units = rank_units(state, limit, role, min_power)
    rows = []
    for position in range(len(units)):
        unit = units[position]
        rows.append((position + 1, unit.uid, unit.role, unit_score(unit)))
    return rows
