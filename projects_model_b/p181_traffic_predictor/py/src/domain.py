"""Traffic segment entities, constants, and the integer forecast model."""
from dataclasses import dataclass

HOUR_FACTORS = (55, 45, 40, 40, 50, 70, 100, 150, 180, 145, 110, 105,
                110, 115, 120, 135, 165, 175, 155, 120, 95, 80, 70, 60)
LEVEL_THRESHOLDS = (("FREE", 6000), ("LIGHT", 9000), ("MODERATE", 11000),
                    ("HEAVY", 14000), ("SEVERE", 10001))


@dataclass
class Segment:
    sid: str
    corridor: str
    length_m: int
    freeflow_kph: int
    capacity_vph: int
    volume_vph: int
    status: str = "OPEN"


def make_segment(sid, corridor, length_m, freeflow_kph, capacity_vph, volume_vph):
    return Segment(sid, corridor, length_m, freeflow_kph, capacity_vph, volume_vph)


def clone_segment(seg):
    return Segment(seg.sid, seg.corridor, seg.length_m, seg.freeflow_kph,
                   seg.capacity_vph, seg.volume_vph, seg.status)


def classify(ratio_bps):
    for name, ceiling in LEVEL_THRESHOLDS:
        if ratio_bps < ceiling:
            return name
    return "SEVERE"


def predict(seg, hour):
    """Compute a deterministic integer forecast for one open segment."""
    demand = seg.volume_vph * HOUR_FACTORS[hour] // 100
    ratio = demand * 10000 // seg.capacity_vph
    speed = seg.freeflow_kph
    if demand > seg.capacity_vph:
        speed = max(5, seg.freeflow_kph * seg.capacity_vph // demand)
    free_sec = max(1, seg.length_m * 3600 // (seg.freeflow_kph * 1000))
    travel_sec = max(1, seg.length_m * 3600 // (speed * 1000))
    delay = max(0, travel_sec - free_sec)
    level = classify(ratio)
    return {
        "speed": speed, "travel": travel_sec, "delay": delay,
        "demand": demand, "level": level, "alert": 1 if level == "SEVERE" else 0,
    }
