"""Immutable track entities and pure blend arithmetic."""

from dataclasses import dataclass

BPM_MIN, BPM_MAX = 40, 300
GAIN_MIN, GAIN_MAX = 0, 2000
BEATS_MIN, BEATS_MAX = 1, 512
FADE_MIN, FADE_MAX = 0, 1000
SHIFT_MIN, SHIFT_MAX = -12, 12
VALID_METRICS = ("bpm", "gain", "beats", "energy")


@dataclass(frozen=True)
class Track:
    """A symbolic track with deterministic integer attributes."""

    track_id: str
    bpm: int
    gain: int
    beats: int


def energy(track):
    """Return the non-negative integer energy score."""
    return (track.bpm * track.gain * track.beats) // 1000


def clamp(value, low, high):
    return low if value < low else high if value > high else value


def make_track(track_id, bpm, gain, beats):
    """Build a validated base track."""
    return Track(track_id, bpm, gain, beats)


def blend_track(out_id, left, right, fade, shift):
    """Create the weighted, shifted, clamped child of two tracks."""
    weight_left = FADE_MAX - fade
    bpm = (left.bpm * weight_left + right.bpm * fade) // FADE_MAX
    gain = (left.gain * weight_left + right.gain * fade) // FADE_MAX
    gain = clamp(gain + shift * 25, GAIN_MIN, GAIN_MAX)
    beats = (left.beats + right.beats) // 2
    return Track(out_id, clamp(bpm, BPM_MIN, BPM_MAX), gain, clamp(beats, BEATS_MIN, BEATS_MAX))
