"""In-memory clip registry and integer score model for FamilyMusicJam."""

DEFAULT_VOLUME = 70
DEFAULT_MUTED = 0


def make_track(tid, instrument, tempo, start, duration, volume, muted):
    return {
        "id": tid,
        "instrument": instrument,
        "tempo": tempo,
        "start": start,
        "duration": duration,
        "volume": volume,
        "muted": muted,
    }


def track_score(tr):
    base = (tr["duration"] // 100) * tr["tempo"]
    if tr["muted"]:
        return base
    return base + tr["volume"] * 10


class Store:
    def __init__(self):
        self.tracks = {}

    def add(self, tr):
        if tr["id"] in self.tracks:
            return False
        self.tracks[tr["id"]] = tr
        return True

    def get(self, tid):
        return self.tracks.get(tid)

    def remove(self, tid):
        return self.tracks.pop(tid, None)

    def count(self):
        return len(self.tracks)

    def all(self):
        return list(self.tracks.values())

    def ids(self):
        return sorted(self.tracks.keys())
