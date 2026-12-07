"""Read-only projections: phase reporting and per-lane state rendering."""

LANE_COUNT = 2


def lane_car(cars, race, lane):
    if lane == 0:
        return cars[race["ia"]]
    return cars[race["ib"]]


def lane_value(race, lane, field_a, field_b):
    if lane == 0:
        return race[field_a]
    return race[field_b]


def format_lane(cars, race, lane):
    car = lane_car(cars, race, lane)
    pos = lane_value(race, lane, "pos_a", "pos_b")
    speed = lane_value(race, lane, "spd_a", "spd_b")
    boost = lane_value(race, lane, "boost_a", "boost_b")
    return "LANE %s %d %d %d %d" % (car["id"], pos, speed, boost, car["nitro"])


def do_state(state, args):
    if len(args) != 0:
        return ["ERR SYNTAX"]
    track_len = state["track_len"]
    race = state["race"]
    if state["track_len"] <= 0 and race is None:
        return ["STATE IDLE 0"]
    out = []
    if race is None:
        out.append("STATE IDLE %d" % track_len)
        return out
    if race["active"]:
        out.append("STATE ACTIVE %d %d" % (track_len, race["ticks"]))
    else:
        out.append("STATE DONE %d %s %d" % (track_len, race["winner"], race["time"]))
    for lane in range(LANE_COUNT):
        out.append(format_lane(state["cars"], race, lane))
    return out
