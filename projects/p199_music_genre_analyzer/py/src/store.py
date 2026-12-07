"""Core track container with stable lookup and removal."""


class Track:
    def __init__(self, track_id, bpm, energy, acoustic, valence, duration):
        self.id = track_id
        self.bpm = bpm
        self.energy = energy
        self.acoustic = acoustic
        self.valence = valence
        self.duration = duration

    def copy(self):
        return Track(self.id, self.bpm, self.energy,
                     self.acoustic, self.valence, self.duration)

    def as_dict(self):
        return {
            "id": self.id,
            "bpm": self.bpm,
            "energy": self.energy,
            "acoustic": self.acoustic,
            "valence": self.valence,
            "duration": self.duration,
        }


class Store:
    def __init__(self):
        self.tracks = {}
        self.actions = []

    def count(self):
        return len(self.tracks)

    def has(self, track_id):
        return track_id in self.tracks

    def get(self, track_id):
        return self.tracks.get(track_id)

    def add(self, track):
        if track.id in self.tracks:
            return False
        self.tracks[track.id] = track
        return True

    def remove(self, track_id):
        if track_id not in self.tracks:
            return None
        return self.tracks.pop(track_id)

    def ordered(self):
        return [self.tracks[key] for key in sorted(self.tracks)]

    def clear_actions(self):
        self.actions = []
