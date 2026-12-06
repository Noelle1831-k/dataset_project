"""Create, update, and delete transitions with strict domain validation."""

from parser import argument_count, in_range, parse_ints
from store import MAX_NODE, MAX_ROADS, Road


def _add_values(args):
    if not argument_count(args, 7):
        return None, "ERR ARGS"
    values = parse_ints(args)
    if values is None:
        return None, "ERR ARGS"
    road_id, src, dst, distance, speed, congestion, accidents = values
    valid = (
        in_range(road_id, 1, 100000)
        and in_range(src, 1, MAX_NODE)
        and in_range(dst, 1, MAX_NODE)
        and in_range(distance, 1, 1000000)
        and in_range(speed, 1, 1000)
        and in_range(congestion, 0, 10)
        and in_range(accidents, 0, 20)
    )
    if not valid:
        return None, "ERR RANGE"
    return values, None


def cmd_add(store, history, args):
    values, error = _add_values(args)
    if error is not None:
        return error
    road_id, src, dst, distance, speed, congestion, accidents = values
    if store.find(road_id) is not None:
        return "ERR DUP"
    if len(store.roads) >= MAX_ROADS:
        return "ERR LIMIT"
    road = Road(road_id, src, dst, distance, speed, congestion, accidents)
    store.add(road)
    history.record_add(road)
    return "OK ADD " + str(road_id)


def cmd_update(store, history, args):
    if not argument_count(args, 3):
        return "ERR ARGS"
    values = parse_ints(args)
    if values is None:
        return "ERR ARGS"
    road_id, congestion, accidents = values
    if not in_range(road_id, 1, 100000):
        return "ERR RANGE"
    if not in_range(congestion, 0, 10) or not in_range(accidents, 0, 20):
        return "ERR RANGE"
    road = store.find(road_id)
    if road is None:
        return "ERR NOTFOUND"
    history.record_update(road, road.congestion, road.accidents)
    road.congestion = congestion
    road.accidents = accidents
    return "OK UPDATE " + str(road_id)


def cmd_del(store, history, args):
    if not argument_count(args, 1):
        return "ERR ARGS"
    values = parse_ints(args)
    if values is None:
        return "ERR ARGS"
    road_id = values[0]
    if not in_range(road_id, 1, 100000):
        return "ERR RANGE"
    road = store.find(road_id)
    if road is None:
        return "ERR NOTFOUND"
    history.record_delete(road)
    store.deactivate(road)
    return "OK DEL " + str(road_id)


def apply_undo(store, history):
    action = history.undo(store)
    if action is None:
        return "ERR EMPTY"
    return "OK UNDO " + action
