"""State-changing road commands and their validation rules."""

from parser import exact_args, parse_int, valid_id
from history import record
from store import get_road, make_road, remove_road, store_road


def command_road(state, args):
    if not exact_args(args, 5):
        return ["ERR ARGS"]
    road_id, left, right, length_text, quality_text = args
    if not valid_id(road_id) or not valid_id(left) or not valid_id(right):
        return ["ERR ID"]
    length = parse_int(length_text)
    quality = parse_int(quality_text)
    if length is None or quality is None:
        return ["ERR NUM"]
    if length < 1 or length > 100000 or quality < 0 or quality > 10000:
        return ["ERR RANGE"]
    if left == right:
        return ["ERR SELF"]
    if get_road(state, road_id) is not None:
        return ["ERR DUP"]
    record(state, "ROAD", road_id, None)
    store_road(state, make_road(road_id, left, right, length, quality))
    return ["OK ROAD " + road_id]


def command_flow(state, args):
    if not exact_args(args, 2):
        return ["ERR ARGS"]
    road_id, flow_text = args
    if not valid_id(road_id):
        return ["ERR ID"]
    flow = parse_int(flow_text)
    if flow is None:
        return ["ERR NUM"]
    if flow < 0 or flow > 100000:
        return ["ERR RANGE"]
    road = get_road(state, road_id)
    if road is None:
        return ["ERR NOTFOUND"]
    record(state, "FLOW", road_id, road)
    road["flow"] = flow
    return ["OK FLOW " + road_id + " " + str(flow)]


def command_accident(state, args):
    if not exact_args(args, 2):
        return ["ERR ARGS"]
    road_id, severity_text = args
    if not valid_id(road_id):
        return ["ERR ID"]
    severity = parse_int(severity_text)
    if severity is None:
        return ["ERR NUM"]
    if severity < 0 or severity > 5:
        return ["ERR RANGE"]
    road = get_road(state, road_id)
    if road is None:
        return ["ERR NOTFOUND"]
    record(state, "ACCIDENT", road_id, road)
    road["accident"] = severity
    return ["OK ACCIDENT " + road_id + " " + str(severity)]


def command_quality(state, args):
    if not exact_args(args, 2):
        return ["ERR ARGS"]
    road_id, quality_text = args
    if not valid_id(road_id):
        return ["ERR ID"]
    quality = parse_int(quality_text)
    if quality is None:
        return ["ERR NUM"]
    if quality < 0 or quality > 10000:
        return ["ERR RANGE"]
    road = get_road(state, road_id)
    if road is None:
        return ["ERR NOTFOUND"]
    record(state, "QUALITY", road_id, road)
    road["quality"] = quality
    return ["OK QUALITY " + road_id + " " + str(quality)]


def command_del(state, args):
    if not exact_args(args, 1):
        return ["ERR ARGS"]
    road_id = args[0]
    if not valid_id(road_id):
        return ["ERR ID"]
    road = get_road(state, road_id)
    if road is None:
        return ["ERR NOTFOUND"]
    record(state, "DEL", road_id, road)
    remove_road(state, road_id)
    return ["OK DEL " + road_id]
