"""State transitions for add, metric update, delete, and inverse replay."""

from history import History
from parser import TOTAL
from store import CAPACITY, Athlete, Store, metric_value


def add_athlete(store, history, athlete_id, name, speed, agility, accuracy):
    """Create an athlete and record the inverse delete action."""
    if store.count() >= CAPACITY:
        return "CAPACITY"
    if store.get(athlete_id) is not None:
        return "DUP"
    athlete = Athlete(athlete_id, name, speed, agility, accuracy)
    if not store.add(athlete):
        return "CAPACITY"
    history.record("ADD", athlete_id)
    return None


def set_metric(store, history, athlete_id, metric, value):
    """Mutate one component and remember its old value for UNDO."""
    athlete = store.get(athlete_id)
    if athlete is None:
        return "NOTFOUND"
    old_value = metric_value(athlete, metric)
    store.set_metric(athlete_id, metric, value)
    history.record("SET", athlete_id, metric=metric, old_value=old_value)
    return None


def delete_athlete(store, history, athlete_id):
    """Remove an athlete but keep a complete snapshot in history."""
    athlete = store.remove(athlete_id)
    if athlete is None:
        return "NOTFOUND"
    history.record("DEL", athlete_id, snapshot=athlete)
    return None


def undo_last(store, history):
    """Pop one action and apply its inverse, returning the replayed kind."""
    action = history.pop()
    if action is None:
        return None
    if action.kind == "ADD":
        store.remove(action.athlete_id)
    elif action.kind == "SET":
        current = store.get(action.athlete_id)
        if current is not None and action.metric != TOTAL:
            store.set_metric(action.athlete_id, action.metric, action.old_value)
    elif action.kind == "DEL":
        store.restore(action.snapshot)
    return action.kind, action.athlete_id
