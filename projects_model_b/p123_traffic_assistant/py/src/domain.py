"""Traffic domain entities, class constants and invariant checks."""

CLASS_BASE_SPEED = {"HWY": 100, "ART": 60, "LOC": 30}
PREFERENCES = ("FASTEST", "SAFEST", "BALANCED")
CONGESTED_FLOW = 700
MAX_FLOW = 1000


class Segment:
    """A directed-free road segment joining two interchange nodes."""

    def __init__(self, sid, a, b, cls, length, flow=0, accidents=0, quality=100):
        self.sid = sid
        self.a = a
        self.b = b
        self.cls = cls
        self.length = length
        self.flow = flow
        self.accidents = accidents
        self.quality = quality

    def speed(self):
        """Effective speed in km/h derived from congestion and road quality."""
        base = CLASS_BASE_SPEED[self.cls]
        speed = base * (100 - self.flow // 10) * (50 + self.quality // 2) // 10000
        if speed < 5:
            return 5
        return speed

    def travel_time(self):
        """Whole seconds needed to traverse the segment."""
        secs = self.length * 3600 // self.speed()
        return secs if secs > 0 else 1

    def weight(self, pref):
        """Routing cost for one of the three preference profiles."""
        secs = self.travel_time()
        if pref == "SAFEST":
            return secs * 2 + self.accidents * 300 + (100 - self.quality) * 50
        if pref == "BALANCED":
            return secs + self.accidents * 120 + (100 - self.quality) * 20
        return secs

    def is_congested(self):
        """Policy predicate used by the report rollup."""
        return self.flow >= CONGESTED_FLOW

    def copy(self):
        """Deep-enough clone so journal snapshots never alias live state."""
        return Segment(self.sid, self.a, self.b, self.cls, self.length,
                       self.flow, self.accidents, self.quality)


def build_segment(sid, a, b, cls, length, quality):
    """Validate invariants and instantiate a fresh zero-flow segment."""
    if not sid or not a or not b or a == b or sid == a or sid == b:
        raise ValueError("ERR ARG")
    if length < 1 or length > 100000:
        raise ValueError("ERR RANGE")
    if quality < 0 or quality > 100:
        raise ValueError("ERR RANGE")
    if cls not in CLASS_BASE_SPEED:
        raise ValueError("ERR ARG")
    return Segment(sid, a, b, cls, length, 0, 0, quality)


def render_segment(seg):
    """Canonical one-line SEG record shared by INSPECT and FILTER."""
    return ("SEG id=%s a=%s b=%s class=%s length=%d flow=%d acc=%d quality=%d time=%d"
            % (seg.sid, seg.a, seg.b, seg.cls, seg.length, seg.flow,
               seg.accidents, seg.quality, seg.travel_time()))
