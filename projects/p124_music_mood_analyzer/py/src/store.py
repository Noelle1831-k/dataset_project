"""Track containers, deterministic mood scoring and store-level indexing."""

MOODS = ["euphoric", "energetic", "happy", "calm", "melancholic", "mellow", "tense"]
TEMPO_MIN = 30
TEMPO_MAX = 300


class Track:
    """A symbolic audio feature vector with a derived mood bucket."""

    def __init__(self, track_id, tempo, energy, valence, acoustic):
        self.track_id = track_id
        self.tempo = tempo
        self.energy = energy
        self.valence = valence
        self.acoustic = acoustic
        self.score = 0
        self.mood = "tense"
        self.recompute()

    def tempo_scaled(self):
        """Compress tempo 30..300 onto a non-negative 0..100 axis."""
        span = self.tempo - TEMPO_MIN
        return span * 100 // (TEMPO_MAX - TEMPO_MIN)

    def recompute(self):
        """Derive integer score and mood label from the raw features."""
        air = 100 - self.acoustic
        weighted = self.energy * 6 + self.valence * 2 + self.tempo_scaled() + air * 2
        self.score = weighted // 5
        self.mood = classify(self.score, self.energy, self.valence)
        return self.score

    def copy(self):
        """Return an independent snapshot used by the undo history."""
        clone = Track(self.track_id, self.tempo, self.energy, self.valence, self.acoustic)
        return clone

    def features(self):
        return [self.tempo, self.energy, self.valence, self.acoustic]


def classify(score, energy, valence):
    """Map a non-negative score plus energy/valence to a mood descriptor."""
    if score >= 145 and energy >= 80:
        return "euphoric"
    if score >= 145:
        return "energetic"
    if score >= 105 and valence >= 60:
        return "happy"
    if score >= 105:
        return "calm"
    if score >= 60 and valence <= 35:
        return "melancholic"
    if score >= 60:
        return "mellow"
    return "tense"


class Store:
    """Id-indexed track table with a monotonically growing revision counter."""

    def __init__(self):
        self.tracks = {}
        self.order = []
        self.revision = 0

    def get(self, track_id):
        if track_id not in self.tracks:
            return None
        return self.tracks[track_id]

    def has(self, track_id):
        return track_id in self.tracks

    def put(self, track):
        """Insert or replace a track, keeping the id index sorted on read."""
        if track.track_id not in self.tracks:
            self.order.append(track.track_id)
        self.tracks[track.track_id] = track
        self.revision += 1

    def remove(self, track_id):
        if track_id not in self.tracks:
            return None
        removed = self.tracks.pop(track_id)
        kept = []
        for existing in self.order:
            if existing != track_id:
                kept.append(existing)
        self.order = kept
        self.revision += 1
        return removed

    def count(self):
        return len(self.tracks)

    def ids(self):
        """Ascending lexicographic id list, computed deterministically."""
        result = list(self.order)
        index = 1
        while index < len(result):
            key = result[index]
            cursor = index - 1
            while cursor >= 0 and result[cursor] > key:
                result[cursor + 1] = result[cursor]
                cursor -= 1
            result[cursor + 1] = key
            index += 1
        return result

    def all_tracks(self):
        found = []
        for track_id in self.ids():
            found.append(self.tracks[track_id])
        return found
