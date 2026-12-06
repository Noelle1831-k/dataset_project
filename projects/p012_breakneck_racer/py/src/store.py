"""Core entity containers and indexed state for Breakneck Racer."""


class Car:
    """A racing car with handling and acceleration characteristics."""

    def __init__(self, cid, speed, accel, handling, mass, owner):
        self.cid = cid
        self.speed = speed
        self.accel = accel
        self.handling = handling
        self.mass = mass
        self.owner = owner

    def key(self):
        return self.cid


class Track:
    """A twisty circuit described by length, grip and corner count."""

    def __init__(self, tid, length, grip, corners):
        self.tid = tid
        self.length = length
        self.grip = grip
        self.corners = corners


class RaceCar:
    """Per race mutable progress record for one car."""

    def __init__(self, cid):
        self.cid = cid
        self.progress = 0
        self.damage = 0
        self.finished = False


class Race:
    """A race binding a track to an ordered field of cars."""

    def __init__(self, rid, track, cars):
        self.rid = rid
        self.track = track
        self.cars = cars
        self.tick = 0

    def find(self, cid):
        for rc in self.cars:
            if rc.cid == cid:
                return rc
        return None


class Store:
    """Registry owning cars, tracks, races and history capacity."""

    def __init__(self):
        self.capacity = 64
        self.cars = {}
        self.tracks = {}
        self.races = {}
        self.initialized = False

    def reset(self, capacity):
        self.capacity = capacity
        self.cars = {}
        self.tracks = {}
        self.races = {}
        self.initialized = True

    def put_car(self, car):
        if car.cid not in self.cars and len(self.cars) >= self.capacity:
            return False
        self.cars[car.cid] = car
        return True

    def put_track(self, track):
        if track.tid not in self.tracks and len(self.tracks) >= self.capacity:
            return False
        self.tracks[track.tid] = track
        return True

    def put_race(self, race):
        if race.rid not in self.races and len(self.races) >= self.capacity:
            return False
        self.races[race.rid] = race
        return True

    def sorted_cars(self):
        return [self.cars[k] for k in sorted(self.cars.keys())]

    def sorted_tracks(self):
        return [self.tracks[k] for k in sorted(self.tracks.keys())]
