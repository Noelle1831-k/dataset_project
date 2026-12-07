"""Segment container, observation slots and snapshot helpers."""

from parser import MAX_OBS_PER_SEG, MAX_SEGMENTS


class Segment:
    def __init__(self, sid, name, cls, lanes, length_m):
        self.sid = sid
        self.name = name
        self.cls = cls
        self.lanes = lanes
        self.length_m = length_m
        self.obs = [None] * MAX_OBS_PER_SEG

    def obs_count(self):
        total = 0
        for slot in self.obs:
            if slot is not None:
                total += 1
        return total

    def slot(self, hour):
        if hour < 0 or hour >= MAX_OBS_PER_SEG:
            return None
        return self.obs[hour]

    def put(self, hour, vehicles, speed, occ):
        old = self.obs[hour]
        self.obs[hour] = (vehicles, speed, occ)
        return old

    def clear(self, hour):
        self.obs[hour] = None


class Store:
    def __init__(self):
        self.segs = {}
        self.order_key = 0

    def count(self):
        return len(self.segs)

    def has_room(self):
        return len(self.segs) < MAX_SEGMENTS

    def get(self, sid):
        return self.segs.get(sid)

    def contains(self, sid):
        return sid in self.segs

    def add(self, seg):
        if len(self.segs) >= MAX_SEGMENTS:
            return False
        if seg.sid in self.segs:
            return False
        self.order_key += 1
        self.segs[seg.sid] = seg
        return True

    def remove(self, sid):
        seg = self.segs.pop(sid, None)
        return seg

    def all_segments(self):
        return [self.segs[key] for key in sorted(self.segs)]


def snapshot(seg):
    slots = []
    for slot in seg.obs:
        if slot is None:
            slots.append(None)
        else:
            slots.append((slot[0], slot[1], slot[2]))
    return (seg.name, seg.cls, seg.lanes, seg.length_m, slots)


def restore(seg, snap):
    seg.name = snap[0]
    seg.cls = snap[1]
    seg.lanes = snap[2]
    seg.length_m = snap[3]
    slots = snap[4]
    for hour in range(MAX_OBS_PER_SEG):
        seg.obs[hour] = slots[hour]


def build_segment(sid, snap):
    seg = Segment(sid, snap[0], snap[1], snap[2], snap[3])
    for hour in range(MAX_OBS_PER_SEG):
        seg.obs[hour] = snap[4][hour]
    return seg
