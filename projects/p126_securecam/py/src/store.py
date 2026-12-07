"""Entity containers, capacity limits and derived camera state."""

MAX_CAMS = 128
MAX_EVENTS = 2000
MAX_HISTORY = 64

STATE_ALERT = "ALERT"
STATE_WARN = "WARN"
STATE_OK = "OK"


class Camera:
    """A registered surveillance camera plus its derived alert counters."""

    __slots__ = ("cid", "zone", "tier", "bitrate", "retention", "active",
                 "alerts", "warns", "sev_sum")

    def __init__(self, cid, zone, tier, bitrate, retention, active):
        self.cid = cid
        self.zone = zone
        self.tier = tier
        self.bitrate = bitrate
        self.retention = retention
        self.active = active
        self.alerts = 0
        self.warns = 0
        self.sev_sum = 0

    def clone(self):
        copy = Camera(self.cid, self.zone, self.tier, self.bitrate,
                      self.retention, self.active)
        copy.alerts = self.alerts
        copy.warns = self.warns
        copy.sev_sum = self.sev_sum
        return copy

    def footprint(self):
        """Bytes retained for one camera: kbps -> bits -> bytes, floored."""
        bits = self.bitrate * 86400 * self.retention
        return bits // 8


class Snapshot:
    """Immutable restore point captured immediately before a mutation."""

    __slots__ = ("cams", "events")

    def __init__(self, cams, events):
        self.cams = cams
        self.events = events


def cam_state(cam):
    """Derive the single display state of a camera from its counters."""
    if cam.alerts > 0:
        return STATE_ALERT
    if cam.warns > 0:
        return STATE_WARN
    return STATE_OK


class State:
    """Whole engine state: camera table, severity log and undo ring."""

    def __init__(self):
        self.cams = {}
        self.events = []
        self.history = []

    def find(self, cid):
        if cid in self.cams:
            return self.cams[cid]
        return None

    def count(self):
        return len(self.cams)

    def add(self, cam):
        if len(self.cams) >= MAX_CAMS:
            return False
        self.cams[cam.cid] = cam
        return True

    def drop(self, cid):
        if cid in self.cams:
            del self.cams[cid]
            return True
        return False

    def append_event(self, cam, severity):
        if len(self.events) >= MAX_EVENTS:
            return False
        self.events.append(severity)
        cam.sev_sum += severity
        if severity >= 7:
            cam.alerts += 1
        else:
            cam.warns += 1
        return True

    def snapshot(self):
        frozen = {}
        for key in self.cams:
            frozen[key] = self.cams[key].clone()
        return Snapshot(frozen, list(self.events))

    def restore(self, snap):
        self.cams = {}
        for key in snap.cams:
            self.cams[key] = snap.cams[key].clone()
        self.events = list(snap.events)
