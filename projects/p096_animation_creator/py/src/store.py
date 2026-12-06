"""Track containers, id lookup and frame-ordered keyframe storage."""

MAX_TRACKS = 256
MAX_KEYS = 128


class Track:
    def __init__(self, tid, name, kind):
        self.id = tid
        self.name = name
        self.kind = kind
        self.frames = []

    def key_count(self):
        return len(self.frames)


def clone_track(track):
    copy = Track(track.id, track.name, track.kind)
    for row in track.frames:
        copy.frames.append([row[0], row[1], row[2], row[3]])
    return copy


class Store:
    def __init__(self):
        self.tracks = []

    def find(self, tid):
        for track in self.tracks:
            if track.id == tid:
                return track
        return None

    def find_index(self, tid):
        i = 0
        while i < len(self.tracks):
            if self.tracks[i].id == tid:
                return i
            i += 1
        return -1

    def add(self, track):
        if len(self.tracks) >= MAX_TRACKS:
            return False
        self.tracks.append(track)
        return True

    def remove_at(self, index):
        if index < 0 or index >= len(self.tracks):
            return None
        return self.tracks.pop(index)


def find_key(track, frame):
    i = 0
    while i < len(track.frames):
        if track.frames[i][0] == frame:
            return i
        i += 1
    return -1


def insert_key(track, frame, x, y, ease):
    if len(track.frames) >= MAX_KEYS:
        return False
    if find_key(track, frame) >= 0:
        return False
    row = [frame, x, y, ease]
    track.frames.append(row)
    i = len(track.frames) - 1
    while i > 0 and track.frames[i - 1][0] > frame:
        track.frames[i] = track.frames[i - 1]
        i -= 1
    track.frames[i] = row
    return True


def remove_key(track, frame):
    index = find_key(track, frame)
    if index < 0:
        return False
    track.frames.pop(index)
    return True
