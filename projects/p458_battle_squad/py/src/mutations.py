from store import Unit, add_unit, find_unit, remove_unit, deployed_count, SQUAD_CAP


def initialize(state):
    state.clear()
    return "OK INIT"


def recruit(state, uid, role, power, armor, hp):
    if find_unit(state, uid) is not None:
        return "ERR", "DUPLICATE", None
    unit = Unit(uid, role, power, armor, hp)
    if not add_unit(state, unit):
        return "ERR", "CAPACITY", None
    return "OK", "RECRUIT", unit


def dismiss(state, uid):
    unit = find_unit(state, uid)
    if unit is None:
        return "ERR", "NO_UNIT", None
    snap = unit.snapshot()
    remove_unit(state, uid)
    return "OK", "DISMISS", snap


def deploy(state, uid):
    unit = find_unit(state, uid)
    if unit is None:
        return "ERR", "NO_UNIT", None
    if unit.deployed:
        return "ERR", "ALREADY_DEPLOYED", None
    if deployed_count(state) >= SQUAD_CAP:
        return "ERR", "SQUAD_FULL", None
    unit.deployed = True
    return "OK", "DEPLOY", unit
