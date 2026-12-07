"""State lookup and single-vehicle reporting."""

from parser import terrain_code


def find_vehicle(race, vid):
    if race is None or not race.initialized:
        return None
    return race.get(vid)


def format_state(vehicle, track_len):
    terrain = terrain_code(vehicle.progress)
    finished = 1 if vehicle.finished else 0
    return "STATE %s %d %d %d %d %d %d %d" % (
        vehicle.vid, vehicle.progress, vehicle.fuel, vehicle.damage,
        vehicle.ticks, finished, vehicle.finish_time, terrain,
    )


def query_vehicle(race, args):
    if len(args) != 1:
        return "ERR ARG_COUNT"
    vehicle = find_vehicle(race, args[0])
    if vehicle is None:
        return "ERR UNKNOWN"
    return format_state(vehicle, race.track_len)


def list_vehicles(race):
    if not race.initialized:
        return []
    return race.all_vehicles()
