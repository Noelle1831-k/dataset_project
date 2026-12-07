"""Entity containers, indexing and capacity limits for the caption engine."""

MAX_VIDEOS = 64
MAX_SEGS = 400
MAX_HISTORY = 32


class Video:
    def __init__(self, vid, title, duration):
        self.vid = vid
        self.title = title
        self.duration = duration
        self.font = "sans"
        self.size = 24
        self.color = "white"
        self.segs = []


class Segment:
    __slots__ = ("sid", "vid", "start", "end", "text")

    def __init__(self, sid, vid, start, end, text):
        self.sid = sid
        self.vid = vid
        self.start = start
        self.end = end
        self.text = text


def new_store():
    return {"videos": {}, "order": [], "next_sid": 1, "history": [], "seg_count": 0}


def get_video(store, vid):
    return store["videos"].get(vid)


def get_segment(store, sid):
    for vid in store["order"]:
        video = store["videos"][vid]
        for seg in video.segs:
            if seg.sid == sid:
                return seg
    return None


def insert_segment(store, seg):
    video = store["videos"].get(seg.vid)
    if video is None:
        return False
    video.segs.append(seg)
    store["seg_count"] += 1
    return True


def remove_segment(store, sid):
    for vid in store["order"]:
        video = store["videos"].get(vid)
        if video is None:
            continue
        for index, seg in enumerate(video.segs):
            if seg.sid == sid:
                del video.segs[index]
                store["seg_count"] -= 1
                return seg
    return None


def add_video(store, video):
    store["videos"][video.vid] = video
    store["order"].append(video.vid)
    return True


def drop_video(store, vid):
    video = store["videos"].pop(vid, None)
    if video is not None:
        store["order"].remove(vid)
        store["seg_count"] -= len(video.segs)
        return video
    return None


def sorted_segments(video):
    return sorted(video.segs, key=lambda seg: (seg.start, seg.sid))
