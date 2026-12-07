"""Core entity containers, lookup helpers and full-state clone/restore."""

MAX_VIDEOS = 64
MAX_SEGMENTS = 32
CAPTION_LOCK = 1


class Video:
    """A registered video asset together with its speech segments."""

    __slots__ = ("vid", "dur", "lang", "base", "segs", "generated", "score", "lines", "cues")

    def __init__(self, vid, dur, lang, base):
        self.vid = vid
        self.dur = dur
        self.lang = lang
        self.base = base
        self.segs = []
        self.generated = False
        self.score = 0
        self.lines = 0
        self.cues = []

    def seg_count(self):
        return len(self.segs)

    def sorted_segs(self):
        return sorted(self.segs, key=lambda seg: (seg["start"], seg["end"]))


class Store:
    """Video registry keyed by id; iteration order is id order."""

    __slots__ = ("videos",)

    def __init__(self):
        self.videos = {}

    def count(self):
        return len(self.videos)

    def at_capacity(self):
        return len(self.videos) >= MAX_VIDEOS

    def has(self, vid):
        return vid in self.videos

    def get(self, vid):
        return self.videos.get(vid)

    def put(self, video):
        self.videos[video.vid] = video
        return video

    def drop(self, vid):
        found = vid in self.videos
        if found:
            del self.videos[vid]
        return found

    def ids(self):
        return sorted(self.videos.keys())

    def all_videos(self):
        return [self.videos[vid] for vid in self.ids()]


def new_store():
    return Store()


def clone_video(video):
    """Deep copy of one asset so snapshots never alias live mutations."""
    copy = Video(video.vid, video.dur, video.lang, video.base)
    copy.segs = [
        {"start": seg["start"], "end": seg["end"], "text": seg["text"]}
        for seg in video.segs
    ]
    copy.generated = video.generated
    copy.score = video.score
    copy.lines = video.lines
    copy.cues = [
        {
            "seg": cue["seg"],
            "start": cue["start"],
            "end": cue["end"],
            "line": cue["line"],
            "text": cue["text"],
        }
        for cue in video.cues
    ]
    return copy


def clone_store(store):
    snapshot = Store()
    for vid in store.ids():
        snapshot.videos[vid] = clone_video(store.videos[vid])
    return snapshot


def restore_store(store, snapshot):
    """Replace live contents with the cloned snapshot contents."""
    store.videos = {}
    for vid in snapshot.ids():
        store.videos[vid] = clone_video(snapshot.videos[vid])
    return store.count()
