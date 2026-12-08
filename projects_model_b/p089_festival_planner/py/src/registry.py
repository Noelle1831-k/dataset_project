"""Indexed artist repository and aggregate festival state counters."""
from domain import DomainError, MAX_ARTISTS, artist_score


class Repository:
    """Mutable festival state with an insertion-stable artist index."""

    def __init__(self):
        self.artists = {}
        self.initialized = False
        self.budget = 0
        self.capacity = 1
        self.weather = 50
        self.competition = 50
        self.day = 0
        self.total_revenue = 0
        self.total_cost = 0
        self.last_attendance = 0
        self.last_satisfaction = 50

    def reset(self, budget, capacity, weather, competition):
        self.artists = {}
        self.initialized = True
        self.budget = budget
        self.capacity = capacity
        self.weather = weather
        self.competition = competition
        self.day = 0
        self.total_revenue = 0
        self.total_cost = 0
        self.last_attendance = 0
        self.last_satisfaction = 50

    def clone(self):
        """Return a deep-enough copy used by rollback snapshots."""
        copy = Repository()
        copy.artists = {key: value.clone() for key, value in self.artists.items()}
        copy.initialized = self.initialized
        copy.budget = self.budget
        copy.capacity = self.capacity
        copy.weather = self.weather
        copy.competition = self.competition
        copy.day = self.day
        copy.total_revenue = self.total_revenue
        copy.total_cost = self.total_cost
        copy.last_attendance = self.last_attendance
        copy.last_satisfaction = self.last_satisfaction
        return copy

    def restore(self, snapshot):
        """Copy snapshot fields back into this live repository."""
        self.artists = {key: value.clone() for key, value in snapshot.artists.items()}
        self.__dict__.update({key: getattr(snapshot, key) for key in (
            "initialized", "budget", "capacity", "weather", "competition", "day",
            "total_revenue", "total_cost", "last_attendance", "last_satisfaction")})

    def find(self, artist_id):
        return self.artists.get(artist_id)

    def add(self, artist):
        if len(self.artists) >= MAX_ARTISTS:
            raise DomainError("LIMIT")
        self.artists[artist.artist_id] = artist

    def remove(self, artist_id):
        artist = self.artists.pop(artist_id, None)
        if artist is None:
            raise DomainError("NOT_FOUND")
        return artist

    @property
    def lineup(self):
        return len(self.artists)

    def active(self):
        return [a for a in self.artists.values() if a.status == "active"]

    def active_sum(self, field):
        values = [getattr(a, field) for a in self.active()]
        total = 0
        for value in values:
            total += value
        return total

    def genre_count(self):
        return len({a.genre for a in self.active()})

    def scores(self):
        return [artist_score(a) for a in self.active()]
