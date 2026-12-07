"""State transitions: create, update and delete plan items with budget guards."""

from parser import ERR_CAPACITY, ERR_NOTFOUND
from store import Item

ADD_KIND = 1
UPDATE_KIND = 2
DEL_KIND = 3


def item_cost(sets, reps, load):
    """Integer fatigue cost; non-negative operands keep floor division portable."""
    return (sets * reps * (50 + load)) // 100


def add_item(store, history, name, sets, reps, load):
    cost = item_cost(sets, reps, load)
    if store.used_cost() + cost > store.capacity:
        return ERR_CAPACITY
    item = Item(store.next_id, name, sets, reps, load)
    store.next_id = store.next_id + 1
    store.items.append(item)
    history.record(ADD_KIND, item.item_id, name, sets, reps, load)
    return "OK ADD %d" % item.item_id


def update_item(store, history, item_id, sets, reps, load):
    item = store.find(item_id)
    if item is None:
        return ERR_NOTFOUND
    new_cost = item_cost(sets, reps, load)
    projected = store.used_cost() - item.cost() + new_cost
    if projected > store.capacity:
        return ERR_CAPACITY
    history.record(UPDATE_KIND, item_id, item.name, item.sets, item.reps, item.load)
    item.sets = sets
    item.reps = reps
    item.load = load
    return "OK UPDATE %d" % item_id


def delete_item(store, history, item_id):
    pos = store.index_of(item_id)
    if pos < 0:
        return ERR_NOTFOUND
    item = store.remove_at(pos)
    history.record(DEL_KIND, item.item_id, item.name, item.sets, item.reps, item.load)
    return "OK DEL %d" % item_id


def apply_mutation(store, history, verb, args):
    """Dispatch a validated mutation tuple coming from the router."""
    if verb == "ADD":
        return add_item(store, history, args[0], args[1], args[2], args[3])
    if verb == "UPDATE":
        return update_item(store, history, args[0], args[1], args[2], args[3])
    return delete_item(store, history, args[0])
