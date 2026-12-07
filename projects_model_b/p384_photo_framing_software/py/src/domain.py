"""Frame-domain constants, immutable entity builders, and scoring rules."""

from dataclasses import dataclass, replace

STYLE_BONUS = {"classic": 100, "modern": 200, "artistic": 300}
EFFECT_BONUS = {"none": 0, "shadow": 50, "vignette": 75}
WIDTH_MIN, WIDTH_MAX = 1, 2000
BORDER_MIN, BORDER_MAX = 0, 500


class DomainError(Exception):
    """Domain-level rejection with a protocol error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


@dataclass(frozen=True)
class Frame:
    """A validated, immutable decorative frame profile."""
    frame_id: str
    style: str
    width: int
    border: int
    effect: str

    def score(self):
        """Compute the exact integer fitness score."""
        return self.width * 2 + self.border * 3 + STYLE_BONUS[self.style] + EFFECT_BONUS[self.effect]

    def with_field(self, key, value):
        """Return a copy with one semantic field replaced."""
        if key == "style":
            if value not in STYLE_BONUS:
                raise DomainError("ARG")
        elif key == "effect":
            if value not in EFFECT_BONUS:
                raise DomainError("ARG")
        elif key == "width":
            if value < WIDTH_MIN or value > WIDTH_MAX:
                raise DomainError("ARG")
        elif key == "border":
            if value < BORDER_MIN or value > BORDER_MAX:
                raise DomainError("ARG")
        else:
            raise DomainError("ARG")
        return replace(self, **{key: value})

    def row(self):
        """Render the canonical single-frame row."""
        return ("%s style=%s width=%d border=%d effect=%s score=%d" %
                (self.frame_id, self.style, self.width, self.border,
                 self.effect, self.score()))


def build_frame(frame_id, style, width, border, effect):
    """Validate scalar ranges and construct a Frame."""
    if style not in STYLE_BONUS or effect not in EFFECT_BONUS:
        raise DomainError("ARG")
    if width < WIDTH_MIN or width > WIDTH_MAX:
        raise DomainError("ARG")
    if border < BORDER_MIN or border > BORDER_MAX:
        raise DomainError("ARG")
    return Frame(frame_id, style, width, border, effect)


def sort_frame_ids(frames, key):
    """Multi-key ordering shared by filtering and leaderboards."""
    if key == "id":
        return sorted(frames, key=lambda f: f.frame_id)
    if key == "border":
        return sorted(frames, key=lambda f: (-f.border, f.frame_id))
    if key == "width":
        return sorted(frames, key=lambda f: (-f.width, f.frame_id))
    return sorted(frames, key=lambda f: (-f.score(), -f.width, f.frame_id))
