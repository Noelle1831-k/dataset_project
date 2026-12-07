"""Entity containers and exact congestion arithmetic."""

MAX_SEGMENTS = 128
STATUS_VALUES = ("FREE", "MODERATE", "HEAVY", "SEVERE")


def score_status(score):
    if score < 2500:
        return "FREE"
    if score < 5000:
        return "MODERATE"
    if score < 7500:
        return "HEAVY"
    return "SEVERE"


def compute_score(lanes, volume, occupancy, incidents):
    capacity = lanes * 1800
    flow = (volume * 10000) // capacity
    if flow > 10000:
        flow = 10000
    base = (2 * flow + 3 * occupancy) // 5
    score = base + incidents * 500
    if score > 10000:
        score = 10000
    return score


def compute_delay(length_m, speed_kmh, score):
    numerator = length_m * 36 * score
    denominator = speed_kmh * 100000
    return numerator // denominator


class Segment:
    __slots__ = ("sid", "name", "lanes", "length", "speed",
                 "volume", "occupancy", "incidents", "score", "status", "delay")

    def __init__(self, sid, name, lanes, length, speed, volume=0,
                 occupancy=0, incidents=0):
        self.sid = sid
        self.name = name
        self.lanes = lanes
        self.length = length
        self.speed = speed
        self.volume = volume
        self.occupancy = occupancy
        self.incidents = incidents
        self.score = 0
        self.status = "FREE"
        self.delay = 0

    def refresh(self):
        self.score = compute_score(self.lanes, self.volume,
                                   self.occupancy, self.incidents)
        self.status = score_status(self.score)
        self.delay = compute_delay(self.length, self.speed, self.score)


class Store:
    def __init__(self):
        self.segments = {}

    def count(self):
        return len(self.segments)

    def get(self, sid):
        return self.segments.get(sid)

    def has(self, sid):
        return sid in self.segments

    def add(self, segment):
        if len(self.segments) >= MAX_SEGMENTS:
            return False
        self.segments[segment.sid] = segment
        return True

    def remove(self, sid):
        if sid not in self.segments:
            return False
        del self.segments[sid]
        return True

    def all_segments(self):
        return list(self.segments.values())

    def restore(self, segments):
        self.segments = {}
        for segment in segments:
            self.segments[segment.sid] = segment

    def snapshot(self):
        copies = []
        for item in self.segments.values():
            copies.append(Segment(item.sid, item.name, item.lanes, item.length,
                                  item.speed, item.volume, item.occupancy,
                                  item.incidents))
            copies[-1].score = item.score
            copies[-1].status = item.status
            copies[-1].delay = item.delay
        return copies
