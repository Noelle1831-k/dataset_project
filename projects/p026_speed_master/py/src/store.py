"""Entity containers, capacity guards and lookup helpers for the racing engine."""

try:
    from . import parser
except ImportError:
    import parser



class Car:
    __slots__ = ("cid", "top", "accel", "grip", "boosts", "laps", "best_ms")

    def __init__(self, cid, top, accel, grip, boosts):
        self.cid = cid
        self.top = top
        self.accel = accel
        self.grip = grip
        self.boosts = boosts
        self.laps = 0
        self.best_ms = -1


class Track:
    __slots__ = ("tid", "length_m", "corners")

    def __init__(self, tid, length_m, corners):
        self.tid = tid
        self.length_m = length_m
        self.corners = corners


class Lap:
    __slots__ = ("cid", "tid", "ms", "boosted", "seq")

    def __init__(self, cid, tid, ms, boosted, seq):
        self.cid = cid
        self.tid = tid
        self.ms = ms
        self.boosted = boosted
        self.seq = seq


class Store:
    def __init__(self):
        self.cars = []
        self.tracks = []
        self.laps = []
        self.seq = 0

    def find_car(self, cid):
        for car in self.cars:
            if car.cid == cid:
                return car
        return None

    def find_track(self, tid):
        for track in self.tracks:
            if track.tid == tid:
                return track
        return None

    def car_index(self, cid):
        for idx in range(len(self.cars)):
            if self.cars[idx].cid == cid:
                return idx
        return -1

    def add_car(self, car):
        if len(self.cars) >= parser.MAX_CARS:
            return "ERR CAP"
        if self.find_car(car.cid) is not None:
            return "ERR DUP_ID"
        self.cars.append(car)
        return None

    def add_track(self, track):
        if len(self.tracks) >= parser.MAX_TRACKS:
            return "ERR CAP"
        if self.find_track(track.tid) is not None:
            return "ERR DUP_ID"
        self.tracks.append(track)
        return None

    def add_lap(self, lap):
        if len(self.laps) >= parser.MAX_LAPS:
            return "ERR CAP"
        self.seq += 1
        lap.seq = self.seq
        self.laps.append(lap)
        return None

    def drop_car(self, cid):
        idx = self.car_index(cid)
        if idx < 0:
            return None
        return self.cars.pop(idx)

    def drop_track(self, tid):
        for idx in range(len(self.tracks)):
            if self.tracks[idx].tid == tid:
                return self.tracks.pop(idx)
        return None

    def pop_lap(self):
        if not self.laps:
            return None
        return self.laps.pop()

    def laps_for_vehicle(self, cid):
        picked = []
        for lap in self.laps:
            if lap.cid == cid:
                picked.append(lap)
        return picked
