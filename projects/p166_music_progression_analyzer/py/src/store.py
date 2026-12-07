"""Entity containers, capacity constants and state restoration helpers."""

MAX_TRACKS = 32
MAX_CHORDS = 24
MAX_HISTORY = 64

# Interval sets (semitones above the chord root) per quality index.
QUALITY_INTERVALS = (
    (0, 4, 7),
    (0, 3, 7),
    (0, 3, 6),
    (0, 4, 8),
    (0, 4, 7, 10),
    (0, 3, 7, 10),
    (0, 4, 7, 11),
)
QUALITY_TENSION = (0, 1, 3, 4, 2, 2, 1)

MAJOR_SCALE = (0, 2, 4, 5, 7, 9, 11)
MINOR_SCALE = (0, 2, 3, 5, 7, 8, 10)


class Track:
    """A named progression: key, mode, tempo and ordered chord pairs."""

    __slots__ = ("tid", "root", "mode", "tempo", "chords")

    def __init__(self, tid, root, mode, tempo, chords):
        self.tid = tid
        self.root = root
        self.mode = mode
        self.tempo = tempo
        self.chords = list(chords)

    def clone(self):
        return Track(self.tid, self.root, self.mode, self.tempo, list(self.chords))

    def length(self):
        return len(self.chords)


class Store:
    """Dictionary-backed track repository with insertion ordering."""

    def __init__(self):
        self.tracks = {}
        self.order = []

    def get(self, tid):
        return self.tracks.get(tid)

    def exists(self, tid):
        return tid in self.tracks

    def count(self):
        return len(self.order)

    def put(self, track):
        if track.tid not in self.tracks:
            self.order.append(track.tid)
        self.tracks[track.tid] = track

    def remove(self, tid):
        if tid in self.tracks:
            del self.tracks[tid]
            self.order.remove(tid)

    def restore(self, tid, snapshot):
        """Restore a snapshot track, or remove the id when snapshot is None."""
        if snapshot is None:
            self.remove(tid)
            return
        self.put(snapshot.clone())

    def all_tracks(self):
        rows = []
        for tid in self.order:
            track = self.tracks.get(tid)
            if track is not None:
                rows.append(track)
        return rows
