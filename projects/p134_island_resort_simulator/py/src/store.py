from dataclasses import dataclass, field


@dataclass
class Facility:
    fid: int
    kind: str
    size: int
    appeal: int
    capacity: int
    upkeep: int
    income: int = 0


@dataclass
class Guest:
    gid: int
    party: int
    pref: str
    nights: int
    stayed: int = 0
    active: bool = True
    spent: int = 0
    happy_sum: int = 0


@dataclass
class State:
    initialized: bool = False
    capital: int = 0
    day: int = 0
    facilities: list = field(default_factory=list)
    guests: list = field(default_factory=list)
    revenue_total: int = 0
    upkeep_total: int = 0
    happy_total: int = 0
    stayed_total: int = 0


def reset_state(capital):
    return State(True, capital)


def find_facility(state, fid):
    for i, item in enumerate(state.facilities):
        if item.fid == fid:
            return i
    return -1


def find_guest(state, gid):
    for i, item in enumerate(state.guests):
        if item.gid == gid:
            return i
    return -1


def add_facility(state, item):
    state.facilities.append(item)
    return True


def add_guest(state, item):
    state.guests.append(item)
    return True


def total_capacity(state):
    return sum(item.capacity for item in state.facilities)


def total_appeal(state):
    return sum(item.appeal for item in state.facilities)


def total_upkeep(state):
    return sum(item.upkeep for item in state.facilities)


def active_guests(state):
    return [item for item in state.guests if item.active]


def occupied_party(state):
    return sum(item.party for item in active_guests(state))


def type_exists(state, kind):
    for item in state.facilities:
        if item.kind == kind:
            return True
    return False
