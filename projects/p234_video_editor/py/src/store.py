"""Clip entity and indexed state container."""

MAX_CLIPS = 1000


class Clip:
    __slots__ = ("cid", "start", "duration", "kind", "gain", "filter", "intensity", "overlays")

    def __init__(self, cid, start, duration, kind, gain):
        self.cid = cid
        self.start = start
        self.duration = duration
        self.kind = kind
        self.gain = gain
        self.filter = "none"
        self.intensity = 0
        self.overlays = 0

    def copy(self):
        other = Clip(self.cid, self.start, self.duration, self.kind, self.gain)
        other.filter = self.filter
        other.intensity = self.intensity
        other.overlays = self.overlays
        return other

    def end(self):
        return self.start + self.duration


class Store:
    def __init__(self):
        self.clips = []

    def count(self):
        return len(self.clips)

    def find_index(self, cid):
        for index in range(len(self.clips)):
            if self.clips[index].cid == cid:
                return index
        return -1

    def find(self, cid):
        index = self.find_index(cid)
        return None if index < 0 else self.clips[index]

    def insert(self, clip):
        if len(self.clips) >= MAX_CLIPS:
            return False
        self.clips.append(clip)
        return True

    def remove_at(self, index):
        if index < 0 or index >= len(self.clips):
            return False
        del self.clips[index]
        return True

    def clone(self):
        fresh = Store()
        fresh.clips = [clip.copy() for clip in self.clips]
        return fresh

    def replace_with(self, other):
        self.clips = [clip.copy() for clip in other.clips]
