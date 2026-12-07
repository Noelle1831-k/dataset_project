class Event:
    __slots__ = ("pitch", "duration", "src")

    def __init__(self, pitch, duration, src):
        self.pitch = pitch
        self.duration = duration
        self.src = src

    def clone(self):
        return Event(self.pitch, self.duration, self.src)


class Track:
    __slots__ = ("id", "root", "mode", "tempo", "level", "notes", "harmony", "score")

    def __init__(self, track_id, root, mode, tempo, level):
        self.id = track_id
        self.root = root
        self.mode = mode
        self.tempo = tempo
        self.level = level
        self.notes = []
        self.harmony = []
        self.score = 0

    def note_count(self):
        return len(self.notes)

    def harmony_count(self):
        return len(self.harmony)

    def clear_harmony(self):
        self.harmony = []
        self.score = 0

    def clone(self):
        copy = Track(self.id, self.root, self.mode, self.tempo, self.level)
        for note in self.notes:
            copy.notes.append(note.clone())
        for event in self.harmony:
            copy.harmony.append(event.clone())
        copy.score = self.score
        return copy

    def note_summary(self):
        if not self.notes:
            return "NONE"
        return ",".join("{}/{}".format(e.pitch, e.duration) for e in self.notes)

    def harmony_summary(self):
        if not self.harmony:
            return "NONE"
        return ",".join("{}/{}".format(e.pitch, e.duration) for e in self.harmony)


class Store:
    def __init__(self):
        self.tracks = []

    def count(self):
        return len(self.tracks)

    def find(self, track_id):
        for track in self.tracks:
            if track.id == track_id:
                return track
        return None

    def append(self, track):
        self.tracks.append(track)

    def remove(self, track):
        for index in range(len(self.tracks)):
            if self.tracks[index] is track:
                self.tracks.pop(index)
                return True
        return False

    def clone(self):
        copy = Store()
        for track in self.tracks:
            copy.tracks.append(track.clone())
        return copy

    def restore(self, snapshot):
        self.tracks = []
        for track in snapshot.tracks:
            self.tracks.append(track.clone())

    def total_notes(self):
        total = 0
        for track in self.tracks:
            total += len(track.notes)
        return total

    def total_harmony(self):
        total = 0
        for track in self.tracks:
            total += len(track.harmony)
        return total
