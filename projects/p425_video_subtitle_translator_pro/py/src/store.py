"""Video and cue containers with index lookups and state snapshots."""

MAX_VIDEOS = 32
MAX_CUES = 256


class Cue:
    def __init__(self, index, start, end, text, trans, status):
        self.index = index
        self.start = start
        self.end = end
        self.text = text
        self.trans = trans
        self.status = status

    def current_text(self):
        if self.status == "raw":
            return self.text
        return self.trans

    def duration(self):
        return self.end - self.start


class Video:
    def __init__(self, vid, src, dst, dur):
        self.vid = vid
        self.src = src
        self.dst = dst
        self.dur = dur
        self.cues = {}

    def find(self, index):
        return self.cues.get(index)

    def count(self):
        return len(self.cues)

    def sorted_cues(self):
        return sorted(self.cues.values(), key=lambda c: (c.start, c.index))

    def span_start(self):
        cues = self.sorted_cues()
        if not cues:
            return 0
        return cues[0].start

    def span_end(self):
        cues = self.sorted_cues()
        if not cues:
            return 0
        return cues[-1].end


def new_store():
    return {}


def lookup(store, vid):
    return store.get(vid)


def create_video(store, vid, src, dst, dur):
    if vid in store or len(store) >= MAX_VIDEOS:
        return None
    video = Video(vid, src, dst, dur)
    store[vid] = video
    return video


def insert_cue(video, cue):
    if cue.index in video.cues:
        return False
    if len(video.cues) >= MAX_CUES:
        return False
    video.cues[cue.index] = cue
    return True


def remove_cue(video, index):
    return video.cues.pop(index, None)


def snapshot(cue):
    return (cue.index, cue.start, cue.end, cue.text, cue.trans, cue.status)


def restore(video, snap):
    index, start, end, text, trans, status = snap
    cue = Cue(index, start, end, text, trans, status)
    video.cues[index] = cue
    return cue
