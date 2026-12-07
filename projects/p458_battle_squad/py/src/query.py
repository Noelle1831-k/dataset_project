def filtered_units(state, role=None, min_power=0):
    result = []
    for unit in state.units:
        if role is not None and unit.role != role:
            continue
        if unit.power < min_power:
            continue
        result.append(unit)
    return result


def ordered_by_id(state):
    result = []
    for unit in state.units:
        result.append(unit)
    result.sort(key=lambda unit: unit.uid)
    return result


def count_role(state, role):
    total = 0
    for unit in state.units:
        if unit.role == role:
            total += 1
    return total


def deployed_units(state):
    result = []
    for unit in state.units:
        if unit.deployed:
            result.append(unit)
    return result
