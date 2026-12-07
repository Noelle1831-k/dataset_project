"""State transitions: vehicle/track registration and the lap simulation."""

try:
    from . import history, parser
except ImportError:
    import history
    import parser

try:
    from .store import Car, Lap, Track
except ImportError:
    from store import Car, Lap, Track


def lap_time_ms(track, car, boosted):
    """Integer-only lap model: even segments with deterministic corner drag."""
    seg_base = track.length_m // track.corners
    remainder = track.length_m % track.corners
    total = 0
    for index in range(track.corners):
        seg_len = seg_base
        if index == track.corners - 1:
            seg_len += remainder
        resistance = (index * 37 + track.corners * 11) % 100 + 20
        speed = car.top * (240 - resistance) // 240
        speed += car.accel // 4
        speed += car.grip * 3 // 10
        if boosted:
            speed = speed * 5 // 4
        if speed < 1:
            speed = 1
        total += seg_len * 3600 // speed
    return total


def cmd_car(store, stack, tokens):
    if len(tokens) != 6:
        return ["ERR ARGS"]
    cid, err = parser.parse_id_arg(tokens, 1)
    if err is not None:
        return [err]
    top, err = parser.parse_int_arg(tokens, 2, 50, 500)
    if err is not None:
        return [err]
    accel, err = parser.parse_int_arg(tokens, 3, 10, 200)
    if err is not None:
        return [err]
    grip, err = parser.parse_int_arg(tokens, 4, 10, 200)
    if err is not None:
        return [err]
    boosts, err = parser.parse_int_arg(tokens, 5, 0, 10)
    if err is not None:
        return [err]
    status = store.add_car(Car(cid, top, accel, grip, boosts))
    if status is not None:
        return [status]
    stack.record(history.Action("CAR", cid, ""))
    return ["OK CAR " + cid]


def cmd_track(store, stack, tokens):
    if len(tokens) != 4:
        return ["ERR ARGS"]
    tid, err = parser.parse_id_arg(tokens, 1)
    if err is not None:
        return [err]
    length_m, err = parser.parse_int_arg(tokens, 2, 100, 10000)
    if err is not None:
        return [err]
    corners, err = parser.parse_int_arg(tokens, 3, 1, 20)
    if err is not None:
        return [err]
    status = store.add_track(Track(tid, length_m, corners))
    if status is not None:
        return [status]
    stack.record(history.Action("TRACK", tid, ""))
    return ["OK TRACK " + tid]


def cmd_run(store, stack, tokens):
    if len(tokens) != 4:
        return ["ERR ARGS"]
    cid, err = parser.parse_id_arg(tokens, 1)
    if err is not None:
        return [err]
    tid, err = parser.parse_id_arg(tokens, 2)
    if err is not None:
        return [err]
    car = store.find_car(cid)
    if car is None:
        return ["ERR NO_CAR"]
    track = store.find_track(tid)
    if track is None:
        return ["ERR NO_TRACK"]
    boost, err = parser.parse_int_arg(tokens, 3, 0, 1)
    if err is not None:
        return [err]
    if boost == 1 and car.boosts <= 0:
        return ["ERR NO_BOOST"]
    prev_best = car.best_ms
    boosted = boost == 1
    if boosted:
        car.boosts -= 1
    elapsed = lap_time_ms(track, car, boosted)
    lap = Lap(cid, tid, elapsed, boosted, 0)
    status = store.add_lap(lap)
    if status is not None:
        if boosted:
            car.boosts += 1
        return [status]
    car.laps += 1
    if car.best_ms < 0 or elapsed < car.best_ms:
        car.best_ms = elapsed
    stack.record(history.Action("RUN", cid, tid, prev_best, boosted))
    return ["LAP " + cid + " " + tid + " " + str(elapsed) + " " + str(car.boosts)]
