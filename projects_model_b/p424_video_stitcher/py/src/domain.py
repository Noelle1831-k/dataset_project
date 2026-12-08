"""Video clip and stitch-project entities with integer invariants."""
from dataclasses import dataclass
MODES = ("cut", "fade", "wipe")
FIELD_LIMITS = {"duration": (100, 600000), "fps": (1, 240),
                "width": (16, 7680), "height": (16, 4320),
                "bitrate": (100, 200000), "quality": (0, 1000)}

@dataclass
class Clip:
    id: str
    duration: int
    fps: int
    width: int
    height: int
    bitrate: int
    quality: int

@dataclass
class Project:
    id: str
    clip_ids: list
    mode: str
    requested: int
    total: int
    smooth: int
    clamped: int
    alerts: str

def valid_field(name, value):
    """Check a numeric clip field against its declared range."""
    low, high = FIELD_LIMITS[name]
    return isinstance(value, int) and low <= value <= high

def assemble_project(pid, clip_ids, mode, requested, clips):
    """Build a project and derive overlap, duration, smoothness and alerts."""
    selected = [clips[cid] for cid in clip_ids]
    total = sum(clip.duration for clip in selected)
    clamped = 0
    penalty = 0
    for left, right in zip(selected, selected[1:]):
        cap_div = 2 if mode == "fade" else 3
        cap = min(left.duration, right.duration) // cap_div
        overlap = 0 if mode == "cut" else min(requested, cap)
        clamped += 1 if overlap < requested and mode != "cut" else 0
        total -= overlap
        penalty += min(1200, abs(left.width * left.height - right.width * right.height) // 500)
        penalty += min(600, abs(left.bitrate - right.bitrate) // 25)
        penalty += abs(left.fps - right.fps) * 20
    mean_quality = sum(clip.quality for clip in selected) // len(selected)
    bonus = {"cut": 0, "fade": 120, "wipe": 80}[mode]
    smooth = max(0, min(10000, mean_quality * 10 - penalty + bonus))
    tags = []
    if total > 180000:
        tags.append("LONG_FORM")
    if smooth < 6000:
        tags.append("LOW_SMOOTHNESS")
    return Project(pid, list(clip_ids), mode, requested, total, smooth,
                   clamped, "|".join(tags) if tags else "NONE")
