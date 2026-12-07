"""Indexed repository for cars, tracks and lap attempts."""
from domain import snapshot


class Registry:
    """Holds every entity plus per-car and per-track secondary indexes."""

    def __init__(self):
        self.cars = {}
        self.tracks = {}
        self.laps = []
        self.car_laps = {}
        self.track_laps = {}

    def has_car(self, ident):
        """Report whether a car id is already registered."""
        return ident in self.cars

    def has_track(self, ident):
        """Report whether a track id is already registered."""
        return ident in self.tracks

    def add_car(self, car):
        """Insert a car and initialise its lap bucket."""
        self.cars[car.ident] = car
        self.car_laps.setdefault(car.ident, [])

    def add_track(self, track):
        """Insert a track and initialise its lap bucket."""
        self.tracks[track.ident] = track
        self.track_laps.setdefault(track.ident, [])

    def add_lap(self, lap):
        """Append a lap and update both secondary indexes."""
        self.laps.append(lap)
        self.car_laps.setdefault(lap.car, []).append(lap)
        self.track_laps.setdefault(lap.track, []).append(lap)

    def get_car(self, ident):
        """Look up a car, returning None when absent."""
        return self.cars.get(ident)

    def get_track(self, ident):
        """Look up a track, returning None when absent."""
        return self.tracks.get(ident)

    def laps_of_car(self, ident):
        """Return the lap list for one car."""
        return self.car_laps.get(ident, [])

    def laps_on_track(self, ident):
        """Return the lap list for one track."""
        return self.track_laps.get(ident, [])

    def counts(self):
        """Aggregate repository counters for report headers."""
        clean = sum(1 for lap in self.laps if lap.clean == 1)
        return (len(self.cars), len(self.tracks), len(self.laps), clean)

    def state(self):
        """Export a value copy suitable for the journal."""
        return snapshot(self.cars, self.tracks, list(self.laps))

    def restore(self, state):
        """Replace all state and rebuild the secondary indexes."""
        cars, tracks, laps = state
        self.cars = dict(cars)
        self.tracks = dict(tracks)
        self.laps = list(laps)
        self.car_laps = {}
        self.track_laps = {}
        for lap in self.laps:
            self.car_laps.setdefault(lap.car, []).append(lap)
            self.track_laps.setdefault(lap.track, []).append(lap)
