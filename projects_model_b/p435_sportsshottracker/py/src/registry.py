"""Indexed in-memory entity repository with aggregate counters."""


class Registry:
    """Dictionary-backed store for athletes and shots, insertion ordered."""

    def __init__(self):
        self.athletes = {}
        self.shots = {}
        self.log_seq = 0

    def count_athletes(self):
        """Number of registered athletes."""
        return len(self.athletes)

    def count_shots(self):
        """Number of live shot records."""
        return len(self.shots)

    def add_athlete(self, athlete):
        """Insert an athlete under its primary key."""
        self.athletes[athlete.athlete_id] = athlete

    def get_athlete(self, athlete_id):
        """Look up an athlete or return None."""
        return self.athletes.get(athlete_id)

    def has_athlete(self, athlete_id):
        """Fast membership probe for the athlete index."""
        return athlete_id in self.athletes

    def add_shot(self, shot):
        """Insert a shot and advance the insertion counter."""
        self.shots[shot.shot_id] = shot
        self.log_seq += 1

    def get_shot(self, shot_id):
        """Look up a shot by numeric id or return None."""
        return self.shots.get(shot_id)

    def remove_shot(self, shot_id):
        """Delete a shot record and return the removed entity."""
        shot = self.shots.pop(shot_id, None)
        return shot

    def replace_shot(self, shot):
        """Overwrite an existing shot while preserving insertion order."""
        self.shots[shot.shot_id] = shot

    def shots_for(self, athlete_id):
        """All shots of one athlete in logging order."""
        return [s for s in self.shots.values() if s.athlete_id == athlete_id]

    def all_shots(self):
        """Snapshot of every live shot in logging order."""
        return list(self.shots.values())

    def snapshot(self):
        """Capture reference-safe copies of both entity indexes."""
        return {"athletes": dict(self.athletes), "shots": dict(self.shots)}

    def load(self, snapshot):
        """Restore a previously captured snapshot verbatim."""
        self.athletes = dict(snapshot["athletes"])
        self.shots = dict(snapshot["shots"])
