"""Indexed athlete repository with lookup and mutation primitives."""

from domain import DomainError, make_athlete, make_performance


class Repository:
    """Owns athletes, performance indexes, and record sequencing."""

    def __init__(self):
        self.athletes = {}
        self.next_seq = 1

    def athlete_count(self):
        """Number of registered profiles."""
        return len(self.athletes)

    def performance_count(self):
        """Number of live performance records."""
        return sum(len(item.records) for item in self.athletes.values())

    def lookup(self, athlete_id):
        """Find a profile or raise NOT_FOUND."""
        athlete = self.athletes.get(athlete_id)
        if athlete is None:
            raise DomainError("NOT_FOUND")
        return athlete

    def find(self, athlete_id):
        """Non-throwing profile lookup for scanners."""
        return self.athletes.get(athlete_id)

    def register_profile(self, athlete_id, sport):
        """Create a unique athlete profile."""
        if athlete_id in self.athletes:
            raise DomainError("EXISTS")
        athlete = make_athlete(athlete_id, sport)
        self.athletes[athlete_id] = athlete
        return athlete

    def log_performance(self, athlete_id, game, score, minutes):
        """Append a unique game record and allocate its sequence."""
        athlete = self.lookup(athlete_id)
        if game in athlete.records:
            raise DomainError("EXISTS")
        record = make_performance(game, score, minutes, self.next_seq)
        self.next_seq += 1
        athlete.records[game] = record
        return record

    def update_performance(self, athlete_id, game, score, minutes):
        """Replace metrics while preserving the original log sequence."""
        athlete = self.lookup(athlete_id)
        old = athlete.records.get(game)
        if old is None:
            raise DomainError("NOT_FOUND")
        fresh = make_performance(game, score, minutes, old.seq)
        athlete.records[game] = fresh
        return fresh, old.score, old.minutes

    def remove_performance(self, athlete_id, game):
        """Delete a record and return it for journaling."""
        athlete = self.lookup(athlete_id)
        record = athlete.records.pop(game, None)
        if record is None:
            raise DomainError("NOT_FOUND")
        return record

    def drop_athlete(self, athlete_id):
        """Undo registration by deleting the whole profile."""
        self.athletes.pop(athlete_id, None)

    def drop_game(self, athlete_id, game):
        """Undo a LOG by deleting its record."""
        athlete = self.find(athlete_id)
        if athlete is not None:
            athlete.records.pop(game, None)

    def restore_game(self, athlete_id, record):
        """Undo REMOVE using a captured record snapshot."""
        athlete = self.find(athlete_id)
        if athlete is not None:
            athlete.records[record.game] = record

    def restore_values(self, athlete_id, game, score, minutes, seq):
        """Undo UPDATE using captured prior values."""
        athlete = self.find(athlete_id)
        if athlete is None or game not in athlete.records:
            return
        athlete.records[game] = make_performance(game, score, minutes, seq)
