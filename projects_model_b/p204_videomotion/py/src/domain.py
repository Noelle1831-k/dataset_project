"""Domain entities, protocol constants and invariant checks."""

MAX_FRAMES = 100000
MAX_DURATION_MS = 86400000
MAX_BPS = 10000
MAX_TRACK_WINDOW = 10000000
MAX_LEADERBOARD_K = 50

ST_OK = 0
ST_BAD_ARG = 1
ST_NOT_FOUND = 2
ST_EMPTY = 3


class Clip:
    """A registered clip with sparse per-frame motion samples."""

    def __init__(self, clip_id, frames, duration_ms):
        self.clip_id = clip_id
        self.frames = frames
        self.duration_ms = duration_ms
        self.marks = {}
        self.mark_count = 0
        self.motion_sum = 0

    def apply_mark(self, frame, bps):
        """Insert or overwrite one sample and keep the rollup coherent."""
        prev = self.marks.get(frame)
        if prev is None:
            self.mark_count += 1
        else:
            self.motion_sum -= prev
        self.marks[frame] = bps
        self.motion_sum += bps
        return prev

    def clear_mark(self, frame):
        """Drop one sample and roll its contribution back out."""
        prev = self.marks.pop(frame, None)
        if prev is not None:
            self.mark_count -= 1
            self.motion_sum -= prev
        return prev

    def consistent(self):
        """Counters must always agree with the sparse sample map."""
        return self.mark_count == len(self.marks) and self.motion_sum == sum(self.marks.values())


def registration_ok(frames, duration_ms):
    """Registration invariants for a clip spec."""
    return 1 <= frames <= MAX_FRAMES and 0 <= duration_ms <= MAX_DURATION_MS


def build_clip(clip_id, frames, duration_ms):
    """Build a clip only when every registration invariant holds."""
    if not registration_ok(frames, duration_ms):
        raise ValueError("clip spec")
    return Clip(clip_id, frames, duration_ms)


def frame_in_clip(clip, frame):
    """Closed-open bounds check for a frame index."""
    return 0 <= frame < clip.frames


def motion_in_bounds(bps):
    """Motion samples live in the closed 0..10000 basis-point range."""
    return 0 <= bps <= MAX_BPS


def label_for(status):
    """Stable textual label for a status code."""
    if status == ST_OK:
        return "OK"
    if status == ST_BAD_ARG:
        return "BAD_ARG"
    if status == ST_NOT_FOUND:
        return "NOT_FOUND"
    if status == ST_EMPTY:
        return "EMPTY"
    return "UNKNOWN"
