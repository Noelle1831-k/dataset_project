"""Domain entities, constants and invariant checks."""

STYLES = ("wave", "bars", "heat")
BPM_MIN = 20
BPM_MAX = 300
BASE_MIN = 40
BASE_MAX = 240
BARS_MIN = 4
BARS_MAX = 32
WIDTH_MIN = 8
WIDTH_MAX = 64
ID_MAX = 16


class Track:
    """A symbolic tempo track with one BPM integer per bar."""

    def __init__(self, track_id, base_bpm, bars, style):
        self.track_id = track_id
        self.base_bpm = base_bpm
        self.bars = bars
        self.style = style
        self.values = initial_values(base_bpm, bars)

    def set_value(self, bar, value):
        """Mutate one bar and return the previous tempo."""
        previous = self.values[bar]
        self.values[bar] = value
        return previous


def initial_values(base_bpm, bars):
    """Build the deterministic opening tempo contour."""
    return [base_bpm + ((index * 3) % 7) - 3 for index in range(bars)]


def valid_style(style):
    """Return true for one of the three render styles."""
    return style in STYLES


def make_track(track_id, base_bpm, bars, style):
    """Validate inputs and construct a track entity."""
    if not track_id or len(track_id) > ID_MAX or not track_id[0].isalpha():
        raise ValueError("bad id")
    if not valid_style(style):
        raise ValueError("bad style")
    if base_bpm < BASE_MIN or base_bpm > BASE_MAX:
        raise ValueError("bad base")
    if bars < BARS_MIN or bars > BARS_MAX:
        raise ValueError("bad bars")
    return Track(track_id, base_bpm, bars, style)


def bar_in_range(track, bar):
    """Check a zero-based bar index against the track length."""
    return 0 <= bar < track.bars


def tempo_in_range(value):
    """Check a per-bar tempo value."""
    return BPM_MIN <= value <= BPM_MAX
