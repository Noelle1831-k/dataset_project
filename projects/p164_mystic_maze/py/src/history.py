"""Snapshot stack recording every state-changing command for UNDO replay."""

from parser import MAX_HISTORY
from store import State


def clone_hero(hero):
    return {
        "id": hero["id"],
        "atk": hero["atk"],
        "def": hero["def"],
        "hp": hero["hp"],
        "maxhp": hero["maxhp"],
        "pos": hero["pos"],
        "score": hero["score"],
        "alive": hero["alive"],
        "bag": list(hero["bag"]),
    }


def clone_state(state):
    copy = State()
    copy.inited = state.inited
    copy.n = state.n
    copy.danger = list(state.danger)
    copy.loot = list(state.loot)
    copy.chamber_item = list(state.chamber_item)
    copy.cleared = list(state.cleared)
    copy.loot_total = state.loot_total
    copy.moves = state.moves
    copy.heroes = []
    for hero in state.heroes:
        copy.heroes.append(clone_hero(hero))
    return copy


def restore_state(state, snapshot):
    state.inited = snapshot.inited
    state.n = snapshot.n
    state.danger = list(snapshot.danger)
    state.loot = list(snapshot.loot)
    state.chamber_item = list(snapshot.chamber_item)
    state.cleared = list(snapshot.cleared)
    state.loot_total = snapshot.loot_total
    state.moves = snapshot.moves
    state.heroes = []
    for hero in snapshot.heroes:
        state.heroes.append(clone_hero(hero))


def push_history(hist, state):
    hist.append(clone_state(state))
    overflow = len(hist) - MAX_HISTORY
    if overflow > 0:
        del hist[0:overflow]


def rollback(hist, state, count):
    applied = 0
    while applied < count and len(hist) > 0:
        snapshot = hist.pop()
        restore_state(state, snapshot)
        applied += 1
    return applied
