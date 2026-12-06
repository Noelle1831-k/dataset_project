"""State transitions for cars, tracks, races and the tick physics engine."""

from store import Car, Track, Race, RaceCar
from parser import to_int

MAX_FIELD = 8


def build_car(tokens):
    """Validate payload and return (car, error) for a CAR command."""
    if len(tokens) != 6:
        return None, "ARG"
    cid, speed, accel, handling, mass, owner = tokens
    vals = []
    for tok, low, high in (
        (speed, 0, 400),
        (accel, 0, 100),
        (handling, 0, 100),
        (mass, 100, 2000),
    ):
        num = to_int(tok)
        if num is None:
            return None, "ARG"
        if num < low or num > high:
            return None, "RANGE"
        vals.append(num)
    return Car(cid, vals[0], vals[1], vals[2], vals[3], owner), None


def build_track(tokens):
    """Validate payload and return (track, error) for a TRACK command."""
    if len(tokens) != 4:
        return None, "ARG"
    tid = tokens[0]
    vals = []
    for tok, low, high in (
        (tokens[1], 1, 100000),
        (tokens[2], 0, 100),
        (tokens[3], 0, 200),
    ):
        num = to_int(tok)
        if num is None:
            return None, "ARG"
        if num < low or num > high:
            return None, "RANGE"
        vals.append(num)
    return Track(tid, vals[0], vals[1], vals[2]), None


def build_race(store, tokens):
    """Validate payload and return (race, error) for a RACE command."""
    if len(tokens) < 4:
        return None, "ARG"
    rid = tokens[0]
    tid = tokens[1]
    count = to_int(tokens[2])
    if count is None:
        return None, "ARG"
    if count < 1 or count > MAX_FIELD:
        return None, "RANGE"
    field = tokens[3:]
    if len(field) != count:
        return None, "ARG"
    if tid not in store.tracks:
        return None, "NOENT"
    seen = set()
    for cid in field:
        if cid in seen:
            return None, "DUP"
        seen.add(cid)
        if cid not in store.cars:
            return None, "NOENT"
    entries = []
    for cid in field:
        entries.append(RaceCar(cid))
    return Race(rid, tid, entries), None


def effective_speed(car, track, damage):
    """Integer effective speed after corners, damage and grip effects."""
    eff = car.speed + car.accel * 3 + car.handling // 4
    eff -= track.corners * (100 - car.handling) // 20
    eff -= damage * 4
    if eff < 0:
        eff = 0
    eff += eff * track.grip // 20000
    if eff < 0:
        eff = 0
    return eff


def damage_gain(car, track, eff):
    """Per tick damage accumulated from cornering load and top speed."""
    raw = track.corners * (300 - car.handling) // 400 - 1
    gain = raw if raw > 0 else 0
    if eff > 320:
        gain += 2
    return gain


def advance(store, race, steps):
    """Advance a race by a number of ticks and return the leader record."""
    for _ in range(steps):
        race.tick += 1
        for rc in race.cars:
            if rc.finished:
                continue
            car = store.cars[rc.cid]
            track = store.tracks[race.track]
            eff = effective_speed(car, track, rc.damage)
            rc.progress += eff
            if rc.progress >= track.length:
                rc.progress = track.length
                rc.finished = True
            gain = damage_gain(car, track, eff)
            rc.damage += gain
            if rc.damage > 100:
                rc.damage = 100
    return leader_of(race)


def leader_of(race):
    """Highest progress car, ties broken by ascending car id."""
    best = None
    for rc in race.cars:
        if best is None:
            best = rc
            continue
        if rc.progress > best.progress:
            best = rc
        elif rc.progress == best.progress and rc.cid < best.cid:
            best = rc
    return best
