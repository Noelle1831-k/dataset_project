"""Feed and aggregate entities plus their invariant checks."""

from lexer import decode_int, decode_label

MAX_FPS = 120
MAX_CONF = 10000
MAX_COUNT = 1000
MAX_DWELL = 600000
MAX_MOTION = 1000
COUNT_SPIKE = 8
DWELL_LONG = 120000


class Aggregate:
    """Per-class running totals for one camera feed."""

    __slots__ = ("cls", "count", "dwell", "motion")

    def __init__(self, cls):
        self.cls = cls
        self.count = 0
        self.dwell = 0
        self.motion = 0

    def absorb(self, count, dwell, motion):
        """Accumulate one accepted detection window."""
        self.count += count
        self.dwell += dwell
        self.motion += motion


class Feed:
    """Registered camera feed: configuration plus observed traffic."""

    __slots__ = ("cam", "zone", "fps", "conf", "windows", "rejected",
                 "alerts", "count", "dwell", "motion", "aggs")

    def __init__(self, cam, zone, fps, conf):
        self.cam = cam
        self.zone = zone
        self.fps = fps
        self.conf = conf
        self.windows = 0
        self.rejected = 0
        self.alerts = 0
        self.count = 0
        self.dwell = 0
        self.motion = 0
        self.aggs = {}

    def aggregate(self, cls):
        """Fetch or lazily create the per-class aggregate."""
        agg = self.aggs.get(cls)
        if agg is None:
            agg = Aggregate(cls)
            self.aggs[cls] = agg
        return agg

    def totals_for(self, cls):
        """Return count/dwell/motion, optionally scoped to one class."""
        if cls is None:
            return (self.count, self.dwell, self.motion)
        agg = self.aggs.get(cls)
        if agg is None:
            return (0, 0, 0)
        return (agg.count, agg.dwell, agg.motion)


def build_feed(cam_raw, zone_raw, fps_raw, conf_raw):
    """Validate raw field strings and construct a feed."""
    cam = decode_label(cam_raw, "cam")
    zone = decode_label(zone_raw, "zone")
    fps = decode_int(fps_raw, 1, MAX_FPS, "fps")
    conf = decode_int(conf_raw, 0, MAX_CONF, "conf")
    return Feed(cam, zone, fps, conf)


def decode_window(cls_raw, conf_raw, count_raw, dwell_raw, motion_raw):
    """Validate a detection window as a plain tuple of integers."""
    cls = decode_label(cls_raw, "cls")
    conf = decode_int(conf_raw, 0, MAX_CONF, "conf")
    count = decode_int(count_raw, 0, MAX_COUNT, "count")
    dwell = decode_int(dwell_raw, 0, MAX_DWELL, "dwell")
    motion = decode_int(motion_raw, 0, MAX_MOTION, "motion")
    return (cls, conf, count, dwell, motion)
