"""Typed waveform-track entities, constants, and integer visual model."""
from dataclasses import dataclass

STYLES = ("wave", "bar", "radial", "particle")
COLORS = ("amber", "cyan", "magenta", "lime", "ice")
STYLE_FACTORS = {
    "wave": (9, 13, 6),
    "bar": (6, 11, 10),
    "radial": (11, 8, 8),
    "particle": (5, 15, 7),
}
COLOR_BIAS = {"amber": 3, "cyan": 7, "magenta": 11, "lime": 5, "ice": 13}
STATUS_ACTIVE = "ACTIVE"


@dataclass(frozen=True)
class Track:
    """One immutable registered visualization project."""
    track_id: str
    bpm: int
    duration: int
    style: str
    color: str
    zoom: int
    status: str = STATUS_ACTIVE


def checksum(track_id):
    """Bounded polynomial checksum used by every derived measurement."""
    total = 0
    for char in track_id:
        total = (total * 131 + ord(char)) % 100003
    return total


def make_track(track_id, bpm, duration, style, color, zoom):
    """Build a validated track or raise ValueError with a stable code."""
    if not track_id or len(track_id) > 16:
        raise ValueError("ARG")
    if style not in STYLES or color not in COLORS:
        raise ValueError("ARG")
    if not 40 <= bpm <= 240:
        raise ValueError("RANGE")
    if not 1000 <= duration <= 600000:
        raise ValueError("RANGE")
    if not 50 <= zoom <= 200:
        raise ValueError("RANGE")
    return Track(track_id, bpm, duration, style, color, zoom)


def visual_metrics(track):
    """Project a track into deterministic low/mid/high visual bands."""
    seed = checksum(track.track_id)
    sf = STYLE_FACTORS[track.style]
    cb = COLOR_BIAS[track.color]
    low = (track.bpm * 19 + seed // 7 + seed % 11 + cb * 11 + sf[0] * 13) % 1000
    mid = (track.duration // 100 + seed // 13 + sf[1] * 17
           + track.zoom * 7 + cb * 5) % 1000
    high = (track.bpm * 7 + track.duration // 133 + seed // 29
            + sf[2] * 19 + cb * 17) % 1000
    peak = max(low, mid, high)
    energy = low + mid + high
    complexity = sum(sf) * 3 + cb + (seed % 97) // 9
    raw = (low * 5 + mid * 3 + high * 2 + track.bpm * 13
           + track.zoom * 17 + cb * 29 + sum(sf) * 31 + seed % 211)
    score = (raw * 10000) // 20000
    band = "low" if low >= mid and low >= high else (
        "high" if high >= mid else "mid")
    return {
        "score": score, "peak": peak, "energy": energy,
        "complexity": complexity, "band": band,
        "low": low, "mid": mid, "high": high,
    }
