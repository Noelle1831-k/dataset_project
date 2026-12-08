"""Caption-domain entities and pure invariant helpers."""
from dataclasses import dataclass, field

STATUS_OK = 0
STATUS_BAD_ARG = 1
STATUS_NOT_FOUND = 2
STATUS_EMPTY = 3


@dataclass
class Cue:
    start_ms: int
    dur_ms: int
    text: str

    def end_ms(self):
        return self.start_ms + self.dur_ms


@dataclass
class Video:
    vid: str
    dur_ms: int
    lang: str
    cues: list = field(default_factory=list)

    def cue_at(self, start_ms):
        for cue in self.cues:
            if cue.start_ms == start_ms:
                return cue
        return None

    def coverage_bp(self):
        covered = sum(cue.dur_ms for cue in self.cues)
        return (covered * 10000) // self.dur_ms

    def chars(self):
        total = 0
        for cue in self.cues:
            total += len(cue.text)
        return total

    def gaps(self):
        if not self.cues:
            return 0
        count = 0
        cursor = 0
        for cue in self.cues:
            if cue.start_ms > cursor:
                count += 1
            cursor = cue.end_ms()
        if cursor < self.dur_ms:
            count += 1
        return count


def make_video(vid, dur_ms, lang):
    """Build a registered video with an empty ordered cue list."""
    return Video(vid, dur_ms, lang, [])


def make_cue(start_ms, dur_ms, text):
    """Build a cue after the lexer has decoded bounded scalars."""
    return Cue(start_ms, dur_ms, text)


def install_cue(video, cue):
    """Insert a cue while preserving start-time order."""
    for other in video.cues:
        if cue.start_ms == other.start_ms:
            return "EXISTS"
        if cue.start_ms < other.end_ms() and other.start_ms < cue.end_ms():
            return "OVERLAP"
    video.cues.append(cue)
    video.cues.sort(key=lambda item: item.start_ms)
    return None


def fits(video, cue):
    """Check containment independently from overlap policy."""
    return cue.start_ms >= 0 and cue.dur_ms > 0 and cue.end_ms() <= video.dur_ms


def remove_cue(video, start_ms):
    """Remove and return the cue beginning exactly at start_ms."""
    for index, cue in enumerate(video.cues):
        if cue.start_ms == start_ms:
            return video.cues.pop(index)
    return None
