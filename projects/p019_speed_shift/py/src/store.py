"""Entity containers, indexing helpers and snapshot / restore support."""

from parser import CliError

MAX_CARS = 64
MAX_TRACKS = 32
MAX_RACES = 512


def new_engine():
    """Build the empty engine state used at process start."""
    return {
        "cars": [],
        "tracks": [],
        "races": [],
        "next_race": 1,
        "history": [],
    }


def find_car(engine, car_id):
    """Linear garage lookup; returns the car dict or None."""
    for car in engine["cars"]:
        if car["id"] == car_id:
            return car
    return None


def find_track(engine, track_id):
    """Linear track lookup; returns the track dict or None."""
    for track in engine["tracks"]:
        if track["id"] == track_id:
            return track
    return None


def find_race(engine, race_id):
    """Locate a race record by its generated identifier."""
    for race in engine["races"]:
        if race["id"] == race_id:
            return race
    return None


def snapshot(engine):
    """Deep copy of the mutable collections, excluding the undo stack."""
    snap = {"cars": [], "tracks": [], "races": [], "next_race": engine["next_race"]}
    for car in engine["cars"]:
        snap["cars"].append(dict(car))
    for track in engine["tracks"]:
        snap["tracks"].append(dict(track))
    for race in engine["races"]:
        copy = dict(race)
        copy["gears"] = list(race["gears"])
        snap["races"].append(copy)
    return snap


def restore(engine, snap):
    """Replace live collections with the contents of a snapshot."""
    engine["next_race"] = snap["next_race"]
    engine["cars"] = [dict(item) for item in snap["cars"]]
    engine["tracks"] = [dict(item) for item in snap["tracks"]]
    races = []
    for race in snap["races"]:
        copy = dict(race)
        copy["gears"] = list(race["gears"])
        races.append(copy)
    engine["races"] = races


def add_car(engine, car_id, top_speed, accel, handling):
    """Append a validated car and return it."""
    if len(engine["cars"]) >= MAX_CARS:
        raise CliError("CAPACITY")
    car = {
        "id": car_id,
        "top": top_speed,
        "accel": accel,
        "handling": handling,
        "races": 0,
        "best": 0,
        "wear": 0,
        "time": 0,
    }
    engine["cars"].append(car)
    return car


def add_track(engine, track_id, length, corners):
    """Append a validated track and return it."""
    if len(engine["tracks"]) >= MAX_TRACKS:
        raise CliError("CAPACITY")
    track = {"id": track_id, "length": length, "corners": corners, "runs": 0}
    engine["tracks"].append(track)
    return track


def next_race_id(engine):
    """Reserve and return the next monotone race identifier."""
    race_id = "R" + str(engine["next_race"])
    engine["next_race"] += 1
    return race_id


def add_race(engine, record):
    """Store a race result, enforcing the fixed capacity budget."""
    if len(engine["races"]) >= MAX_RACES:
        raise CliError("CAPACITY")
    record["seq"] = engine["next_race"]
    record["id"] = next_race_id(engine)
    engine["races"].append(record)
    return record
