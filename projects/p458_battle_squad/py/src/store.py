ROSTER_CAP = 32
SQUAD_CAP = 5


class Unit:
    __slots__ = ("uid", "role", "power", "armor", "hp", "deployed")

    def __init__(self, uid, role, power, armor, hp):
        self.uid = uid
        self.role = role
        self.power = power
        self.armor = armor
        self.hp = hp
        self.deployed = False

    def snapshot(self):
        return {
            "uid": self.uid,
            "role": self.role,
            "power": self.power,
            "armor": self.armor,
            "hp": self.hp,
            "deployed": self.deployed,
        }


class State:
    def __init__(self):
        self.units = []

    def clear(self):
        self.units = []


def create_state():
    return State()


def find_unit(state, uid):
    for unit in state.units:
        if unit.uid == uid:
            return unit
    return None


def add_unit(state, unit):
    if len(state.units) >= ROSTER_CAP:
        return False
    state.units.append(unit)
    return True


def remove_unit(state, uid):
    for index in range(len(state.units)):
        if state.units[index].uid == uid:
            unit = state.units[index]
            del state.units[index]
            return unit
    return None


def deployed_count(state):
    count = 0
    for unit in state.units:
        if unit.deployed:
            count += 1
    return count


def restore_unit(state, snap):
    unit = Unit(snap["uid"], snap["role"], snap["power"], snap["armor"], snap["hp"])
    unit.deployed = snap["deployed"]
    state.units.append(unit)
    return unit
