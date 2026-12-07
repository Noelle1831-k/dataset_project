"""Domain entities, gear tables and integer physics for Speed Shift."""

GEAR_MIN = 1
GEAR_MAX = 8
TOP_MIN, TOP_MAX = 100, 400
ACC_MIN, ACC_MAX = 1, 100
GRIP_MIN, GRIP_MAX = 1, 100
LAPS_MIN, LAPS_MAX = 1, 20
TRACK_MIN, TRACK_MAX = 100, 5000

STATUS_ERR = {
    "syntax": "ERR BAD_SYNTAX",
    "arg": "ERR BAD_ARG",
    "gear": "ERR BAD_GEAR",
    "dup": "ERR DUP_ID",
    "missing": "ERR NOT_FOUND",
    "over": "ERR RACE_OVER",
    "history": "ERR NO_HISTORY",
    "empty": "ERR EMPTY",
}


def gear_cap(top, gear):
    """Absolute speed ceiling of a gear: top * gear / 8, integer floor."""
    return (top * gear) // GEAR_MAX


def build_car(car_id, top, accel, grip):
    """Build a validated car record."""
    return {"id": car_id, "top": top, "accel": accel, "grip": grip}


def build_entrant(car):
    """Fresh per-race entrant state for a registered car."""
    return {
        "id": car["id"],
        "top": car["top"],
        "accel": car["accel"],
        "grip": car["grip"],
        "gear": 1,
        "speed": 0,
        "dist": 0,
        "laps": 0,
        "tick": 0,
        "finished": False,
    }


def effective_cap(car, gear):
    """Grip shaves the theoretical gear ceiling; never negative."""
    cap = gear_cap(car["top"], gear)
    loss = (cap * (100 - car["grip"])) // 400
    value = cap - loss
    return value if value > 0 else 0


def advance(car, gear):
    """Apply one second of gear-shifted physics; returns (speed, dist, gear)."""
    prev = car["gear"]
    jump = gear - prev
    boost = car["accel"] * 2
    penalty = jump if jump > 1 else 1
    boost = boost // penalty
    if jump <= -2:
        boost = 0
    cap = effective_cap(car, gear)
    speed = car["speed"]
    if cap >= speed:
        target = speed + boost
        speed = cap if target > cap else target
    else:
        drop = ((speed - cap) * car["grip"]) // 200
        speed = speed - drop
        if speed < cap:
            speed = cap
    covered = (speed * 1000) // 3600
    return speed, car["dist"] + covered, gear


def laps_for(dist, track):
    """Completed lap count for a distance on a track."""
    return dist // track if track > 0 else 0
