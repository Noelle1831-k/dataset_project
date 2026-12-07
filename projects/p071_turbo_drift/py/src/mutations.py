"""State-changing command handlers."""

from history import record_drift
from parser import in_range, parse_int, valid_id


def cmd_init(tokens, store):
    if len(tokens) != 3:
        return "ERR SYNTAX"
    track = parse_int(tokens[1])
    grip = parse_int(tokens[2])
    if not in_range(track, 10, 10000) or not in_range(grip, 1, 100):
        return "ERR ARG"
    store.reset(track, grip)
    return "OK INIT track=%d grip=%d" % (track, grip)


def cmd_car(tokens, store):
    if not store.ready:
        return "ERR NO_INIT"
    if len(tokens) != 2 and len(tokens) != 4:
        return "ERR SYNTAX"
    cid = tokens[1]
    if not valid_id(cid):
        return "ERR ARG"
    if len(tokens) == 2:
        removed = store.remove_car(cid)
        if removed is None:
            return "ERR CAR_ACTIVE"
        if not removed:
            return "ERR NO_CAR"
        return "OK CAR id=%s mode=remove" % cid
    power = parse_int(tokens[2])
    grip = parse_int(tokens[3])
    if not in_range(power, 1, 1000) or not in_range(grip, 1, 100):
        return "ERR ARG"
    made = store.add_car(cid, power, grip)
    if made is None:
        return "ERR LIMIT"
    car, mode = made
    return "OK CAR id=%s power=%d grip=%d mode=%s" % (car["id"], power, grip, mode)


def cmd_select(tokens, store):
    if not store.ready:
        return "ERR NO_INIT"
    if len(tokens) != 2:
        return "ERR SYNTAX"
    cid = tokens[1]
    if not valid_id(cid):
        return "ERR ARG"
    car = store.find_car(cid)
    if car is None:
        return "ERR NO_CAR"
    store.active = cid
    return "OK SELECT id=%s pos=%d" % (cid, store.pos)


def cmd_drift(tokens, store):
    if not store.ready:
        return "ERR NO_INIT"
    if len(tokens) != 4:
        return "ERR SYNTAX"
    speed = parse_int(tokens[1])
    angle = parse_int(tokens[2])
    ticks = parse_int(tokens[3])
    if not in_range(speed, 1, 300) or not in_range(angle, 1, 90) or not in_range(ticks, 1, 20):
        return "ERR ARG"
    if store.active is None:
        return "ERR NO_CAR"
    car = store.find_car(store.active)
    if car is None:
        return "ERR NO_CAR"
    move = ((speed + 10) * ticks) // 20
    if move < ticks:
        move = ticks
    if store.pos + move > store.track:
        return "ERR TRACK_END"
    record_drift(store, car)
    start_score = store.score
    store.pos += move
    store.seq += 1
    event_seq = store.seq
    for _ in range(ticks):
        base = (speed * (angle + 10) * (car["grip"] + store.grip)) // 500
        if store.tire >= 80:
            base = (base * 3) // 4
        store.combo += 1
        if store.combo > 10:
            store.combo = 10
        gain = base + store.combo * 10
        store.score += gain
        wear = (speed + angle) // 60
        if wear < 1:
            wear = 1
        store.tire += wear
        if store.tire > 100:
            store.tire = 100
    if store.pos == store.track:
        store.score += 500 + store.combo * 25
    gain = store.score - start_score
    event = {
        "seq": event_seq, "car": car["id"], "speed": speed, "angle": angle,
        "ticks": ticks, "gain": gain, "end": store.pos,
    }
    store.events.append(event)
    if gain > car["best"]:
        car["best"] = gain
    car["runs"] += 1
    return "OK DRIFT seq=%d car=%s gain=%d pos=%d score=%d combo=%d tire=%d" % (
        event_seq, car["id"], gain, store.pos, store.score, store.combo, store.tire)
