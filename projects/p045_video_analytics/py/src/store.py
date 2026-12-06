KIND_SET = ("SECURITY", "RETAIL", "SPORTS")


class Segment:
    __slots__ = ("sid", "action", "obj", "count", "start", "end")

    def __init__(self, sid, action, obj, count, start, end):
        self.sid = sid
        self.action = action
        self.obj = obj
        self.count = count
        self.start = start
        self.end = end

    def span(self):
        return self.end - self.start


class Video:
    __slots__ = ("vid", "camera", "kind", "duration", "segs", "moves", "path", "posx", "posy")

    def __init__(self, vid, camera, kind, duration):
        self.vid = vid
        self.camera = camera
        self.kind = kind
        self.duration = duration
        self.segs = []
        self.moves = 0
        self.path = 0
        self.posx = 0
        self.posy = 0

    def total_objects(self):
        total = 0
        for seg in self.segs:
            total += seg.count
        return total

    def segment_count(self):
        return len(self.segs)


class Store:
    def __init__(self):
        self.videos = {}
        self.history = []
        self.next_sid = 1

    def find(self, vid):
        if vid in self.videos:
            return self.videos[vid]
        return None

    def exists(self, vid):
        return vid in self.videos

    def insert(self, video):
        self.videos[video.vid] = video

    def remove(self, vid):
        if vid in self.videos:
            del self.videos[vid]
            return True
        return False

    def allocate_sid(self):
        sid = self.next_sid
        self.next_sid = self.next_sid + 1
        return sid

    def video_count(self):
        return len(self.videos)

    def record(self, kind, vid, existed, snapshot):
        self.history.append((kind, vid, existed, snapshot))
        return len(self.history)

    def pop_history(self):
        if len(self.history) == 0:
            return None
        return self.history.pop()


def clone_video(video):
    if video is None:
        return None
    copy = Video(video.vid, video.camera, video.kind, video.duration)
    copy.moves = video.moves
    copy.path = video.path
    copy.posx = video.posx
    copy.posy = video.posy
    for seg in video.segs:
        copy.segs.append(Segment(seg.sid, seg.action, seg.obj, seg.count, seg.start, seg.end))
    return copy


def make_segment(sid, action, obj, count, start, end):
    return Segment(sid, action, obj, count, start, end)
