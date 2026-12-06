"""Entity containers and index helpers for synced subtitle tracks."""

MAX_TRACKS = 64
MAX_CUES = 2000
MAX_OFFSET = 2000000
MIN_BP = 5000
MAX_BP = 20000

ACTIVE = 1
DROPPED = 0


class Cue:
    __slots__ = ("start", "end", "text")

    def __init__(self, start, end, text):
        self.start = start
        self.end = end
        self.text = text


class Track:
    __slots__ = ("tid", "video_hash", "fps", "cap", "cues", "offset", "bp", "state")

    def __init__(self, tid, video_hash, fps, cap):
        self.tid = tid
        self.video_hash = video_hash
        self.fps = fps
        self.cap = cap
        self.cues = []
        self.offset = 0
        self.bp = 10000
        self.state = ACTIVE

    def room_left(self):
        return self.cap - len(self.cues)


class Store:
    def __init__(self):
        self.tracks = {}
        self.order = []

    def find(self, tid):
        track = self.tracks.get(tid)
        if track is None:
            return None
        if track.state != ACTIVE:
            return None
        return track

    def acquire(self, tid, video_hash, fps, cap):
        if tid in self.tracks:
            return None
        if len(self.tracks) >= MAX_TRACKS:
            return None
        if cap > MAX_CUES:
            return None
        track = Track(tid, video_hash, fps, cap)
        self.tracks[tid] = track
        self.order.append(tid)
        return track

    def revive(self, tid):
        track = self.tracks.get(tid)
        if track is None:
            return None
        track.state = ACTIVE
        return track

    def active_tracks(self):
        result = []
        for tid in self.order:
            track = self.tracks[tid]
            if track.state == ACTIVE:
                result.append(track)
        return result

    def active_count(self):
        return len(self.active_tracks())


def effective_start(track, cue):
    scaled = (cue.start * track.bp + 5000) // 10000
    value = scaled + track.offset
    if value < 0:
        return 0
    return value


def effective_end(track, cue):
    scaled = (cue.end * track.bp + 5000) // 10000
    value = scaled + track.offset
    if value < 0:
        return 0
    return value


def effective_duration(track, cue):
    span = effective_end(track, cue) - effective_start(track, cue)
    if span < 0:
        return 0
    return span
