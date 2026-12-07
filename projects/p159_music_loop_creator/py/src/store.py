"""In-memory track store with deterministic id keyed lookup."""

MAX_TRACKS = 200


class Track:
    """A single loop track with derived bar length."""

    def __init__(self, track_id, instrument, pattern, beats, gain=80, active=1):
        self.id = track_id
        self.instrument = instrument
        self.pattern = pattern
        self.beats = beats
        self.bars = (beats + 3) // 4
        self.gain = gain
        self.active = active

    def copy(self):
        return Track(self.id, self.instrument, self.pattern,
                     self.beats, self.gain, self.active)


class Store:
    """Track container plus the global tempo setting."""

    def __init__(self):
        self.tempo = 120
        self.tracks = {}

    def has(self, track_id):
        return track_id in self.tracks

    def get(self, track_id):
        if track_id not in self.tracks:
            return None
        return self.tracks[track_id]

    def put(self, track):
        self.tracks[track.id] = track

    def remove(self, track_id):
        if track_id in self.tracks:
            del self.tracks[track_id]

    def count(self):
        return len(self.tracks)

    def all_tracks(self):
        return list(self.tracks.values())

    def is_full(self):
        return len(self.tracks) >= MAX_TRACKS
