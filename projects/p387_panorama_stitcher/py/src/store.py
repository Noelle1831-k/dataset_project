"""Frame records and the panorama canvas store."""

CAPACITY = 256


class Frame:
    __slots__ = ("fid", "x", "y", "w", "h", "lum")

    def __init__(self, fid, x, y, w, h, lum):
        self.fid = fid
        self.x = x
        self.y = y
        self.w = w
        self.h = h
        self.lum = lum

    def area(self):
        return self.w * self.h


class Store:
    def __init__(self, capacity=CAPACITY):
        self.capacity = capacity
        self.frames = []
        self.by_id = {}

    def find(self, fid):
        return self.by_id.get(fid)

    def is_full(self):
        return len(self.frames) >= self.capacity

    def insert(self, frame):
        if frame.fid in self.by_id:
            return False
        if self.is_full():
            return False
        self.frames.append(frame)
        self.by_id[frame.fid] = frame
        return True

    def erase(self, fid):
        frame = self.by_id.pop(fid, None)
        if frame is None:
            return None
        index = 0
        while index < len(self.frames):
            if self.frames[index] is frame:
                del self.frames[index]
                break
            index += 1
        return frame

    def count(self):
        return len(self.frames)

    def span_width(self):
        if not self.frames:
            return 0
        low = self.frames[0].x
        high = self.frames[0].x + self.frames[0].w
        for frame in self.frames[1:]:
            left = frame.x
            right = frame.x + frame.w
            if left < low:
                low = left
            if right > high:
                high = right
        return high - low
