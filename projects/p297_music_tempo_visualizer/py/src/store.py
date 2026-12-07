"""Entity containers and sample indexing for tempo tracks."""


class Track:
    def __init__(self, tid, base):
        self.tid = tid
        self.base = base
        self.samples = []

    def last_ms(self):
        if not self.samples:
            return -1
        return self.samples[-1][0]

    def index_of(self, ms):
        low = 0
        high = len(self.samples) - 1
        while low <= high:
            mid = low + (high - low) // 2
            if self.samples[mid][0] == ms:
                return mid
            if self.samples[mid][0] < ms:
                low = mid + 1
            else:
                high = mid - 1
        return -1

    def add_sample(self, ms, bpm):
        self.samples.append((ms, bpm))
        return True

    def insert_sample(self, ms, bpm):
        pos = 0
        while pos < len(self.samples) and self.samples[pos][0] < ms:
            pos += 1
        if pos < len(self.samples) and self.samples[pos][0] == ms:
            return False
        self.samples.insert(pos, (ms, bpm))
        return True

    def set_sample(self, ms, bpm):
        pos = self.index_of(ms)
        if pos < 0:
            return False
        self.samples[pos] = (ms, bpm)
        return True

    def del_sample(self, ms):
        pos = self.index_of(ms)
        if pos < 0:
            return False
        self.samples.pop(pos)
        return True

    def bpm_values(self):
        return [pair[1] for pair in self.samples]


class Store:
    def __init__(self):
        self.tracks = {}

    def exists(self, tid):
        return tid in self.tracks

    def get(self, tid):
        if tid not in self.tracks:
            return None
        return self.tracks[tid]

    def create(self, tid, base):
        if tid in self.tracks:
            return False
        self.tracks[tid] = Track(tid, base)
        return True

    def drop(self, tid):
        if tid not in self.tracks:
            return None
        track = self.tracks.pop(tid)
        return track

    def restore(self, track):
        self.tracks[track.tid] = track
        return True

    def ids(self):
        return list(self.tracks.keys())

    def size(self):
        return len(self.tracks)
