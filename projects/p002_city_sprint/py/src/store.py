import copy
from dataclasses import dataclass, field


TRACK_LEN = 5000
MAX_CAPACITY = 64
MAX_NAME = 20


@dataclass
class Racer:
    rid: int
    name: str
    speed: int
    handling: int
    stamina: int
    progress: int = 0
    finished: bool = False
    finish_tick: int = 0


@dataclass
class RaceState:
    capacity: int = 0
    initialized: bool = False
    elapsed: int = 0
    racers: list = field(default_factory=list)


def new_state():
    return RaceState()


def reset_state(state, capacity):
    state.capacity = capacity
    state.initialized = True
    state.elapsed = 0
    state.racers = []


def find_racer(state, rid):
    for racer in state.racers:
        if racer.rid == rid:
            return racer
    return None


def can_add(state, rid):
    if not state.initialized:
        return "STATE"
    if len(state.racers) >= state.capacity:
        return "FULL"
    if find_racer(state, rid) is not None:
        return "DUP"
    return None


def add_racer(state, racer):
    state.racers.append(racer)


def remove_racer(state, rid):
    for index, racer in enumerate(state.racers):
        if racer.rid == rid:
            del state.racers[index]
            return racer
    return None


def copy_state(state):
    racers = [copy.copy(racer) for racer in state.racers]
    return RaceState(state.capacity, state.initialized, state.elapsed, racers)


def restore_state(state, snapshot):
    state.capacity = snapshot.capacity
    state.initialized = snapshot.initialized
    state.elapsed = snapshot.elapsed
    state.racers = [copy.copy(racer) for racer in snapshot.racers]
