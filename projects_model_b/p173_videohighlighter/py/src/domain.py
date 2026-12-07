"""Video and highlight-segment entities plus domain bounds checks."""

from dataclasses import dataclass, field

DURATION_MIN = 1000
DURATION_MAX = 3_600_000
SCORE_MIN = 0
SCORE_MAX = 10_000
SEGMENT_MIN_MS = 100
MAX_SEGMENTS = 1000


@dataclass
class Segment:
    """A candidate highlight interval within one video."""

    sid: str
    start: int
    end: int
    score: int

    def length(self):
        """Return the interval length in milliseconds."""
        return self.end - self.start


@dataclass
class Video:
    """A registered video and its mutable candidate pool."""

    video_id: str
    duration: int
    segments: dict = field(default_factory=dict)

    def count(self):
        """Return the number of candidate segments."""
        return len(self.segments)

    def total_score(self):
        """Return the integer sum of candidate engagement scores."""
        total = 0
        for segment in self.segments.values():
            total += segment.score
        return total


def make_video(video_id, duration):
    """Build a validated video entity."""
    return Video(video_id=video_id, duration=duration, segments={})


def make_segment(sid, start, end, score):
    """Build a highlight segment after the caller has checked its range."""
    return Segment(sid=sid, start=start, end=end, score=score)


def valid_duration(duration):
    """Return whether a video duration lies on the supported millisecond range."""
    return DURATION_MIN <= duration <= DURATION_MAX


def valid_score(score):
    """Return whether an engagement score is inside basis-point bounds."""
    return SCORE_MIN <= score <= SCORE_MAX


def valid_interval(start, end, duration):
    """Require a usable, in-video interval of at least SEGMENT_MIN_MS."""
    return 0 <= start < end <= duration and end - start >= SEGMENT_MIN_MS


def find_segment(video, sid):
    """Look up a segment, returning None when the video has no such id."""
    if video is None:
        return None
    return video.segments.get(sid)
