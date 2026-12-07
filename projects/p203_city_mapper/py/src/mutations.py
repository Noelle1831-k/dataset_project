"""Stateful create/update/delete transitions and their inverse records."""

from store import CAPACITY


def apply_add(store, history, mode, src, dst, dist, dur):
    if store.size() >= CAPACITY:
        return ["ERR CAPACITY"]
    leg = store.alloc(mode, src, dst, dist, dur)
    history.record_add(leg)
    return ["OK " + str(leg.leg_id)]


def apply_update(store, history, leg_id, dist, dur):
    leg = store.find(leg_id)
    if leg is None:
        return ["ERR NOT_FOUND"]
    history.record_update(leg)
    leg.dist = dist
    leg.dur = dur
    return ["OK " + str(leg_id)]


def apply_delete(store, history, leg_id):
    leg = store.find(leg_id)
    if leg is None:
        return ["ERR NOT_FOUND"]
    history.record_delete(leg)
    store.drop(leg_id)
    return ["OK " + str(leg_id)]
