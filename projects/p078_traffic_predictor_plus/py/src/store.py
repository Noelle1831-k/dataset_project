"""Entity containers and normalized indexing for the road network."""

MAX_SEGMENTS = 200
OBS_HOURS = 24
MAX_INCIDENTS = 32


class Segment:
    """One directed road segment plus its per-hour observation buckets."""

    def __init__(self, sid, frm, to, length, capacity):
        self.sid = sid
        self.frm = frm
        self.to = to
        self.length = length
        self.capacity = capacity
        self.obs_cnt = [0] * OBS_HOURS
        self.obs_sum = [0] * OBS_HOURS
        self.incidents = []

    def clone(self):
        copy = Segment(self.sid, self.frm, self.to, self.length, self.capacity)
        copy.obs_cnt = list(self.obs_cnt)
        copy.obs_sum = list(self.obs_sum)
        copy.incidents = list(self.incidents)
        return copy

    def add_observation(self, hour, flow):
        self.obs_cnt[hour] += 1
        self.obs_sum[hour] += flow


class Store:
    """Segment table keyed by identifier with deterministic iteration order."""

    def __init__(self):
        self.segments = {}
        self.obs_total = 0
        self.inc_total = 0

    def clone(self):
        copy = Store()
        for sid in self.segments:
            copy.segments[sid] = self.segments[sid].clone()
        copy.obs_total = self.obs_total
        copy.inc_total = self.inc_total
        return copy

    def size(self):
        return len(self.segments)

    def full(self):
        return len(self.segments) >= MAX_SEGMENTS

    def get(self, sid):
        return self.segments.get(sid)

    def insert(self, segment):
        self.segments[segment.sid] = segment

    def ids(self):
        """Ascending identifier order used by listing and ranking."""
        return sorted(self.segments.keys())

    def outgoing(self, node):
        """Segments leaving a node, ascending by identifier."""
        result = []
        for sid in self.ids():
            seg = self.segments[sid]
            if seg.frm == node:
                result.append(seg)
        return result

    def all_segments(self):
        return [self.segments[sid] for sid in self.ids()]
