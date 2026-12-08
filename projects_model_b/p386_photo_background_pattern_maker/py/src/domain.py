"""Canvas, pattern and shape entities with integer scoring rules."""
from dataclasses import dataclass, field
from typing import List, Optional

from lexer import STYLE_BONUS


@dataclass
class Pattern:
    style: str
    scale: int
    opacity: int
    color: str


@dataclass
class Shape:
    kind: str
    x: int
    y: int
    size: int


def color_luma(color):
    """Compute a deterministic weighted luminance from RRGGBB."""
    red = int(color[0:2], 16)
    green = int(color[2:4], 16)
    blue = int(color[4:6], 16)
    return (red * 3 + green * 6 + blue * 10) // 10


@dataclass
class Canvas:
    ident: str
    width: int
    height: int
    tone: int
    pattern: Optional[Pattern] = None
    shapes: List[Shape] = field(default_factory=list)

    def has_pattern(self):
        """Report whether a pattern layer is present."""
        return self.pattern is not None

    def shape_count(self):
        """Return the number of decorative elements."""
        return len(self.shapes)

    def score(self):
        """Integer pattern-quality score, zero without a pattern."""
        if self.pattern is None:
            return 0
        p = self.pattern
        total = self.tone * 2 + color_luma(p.color) * 2
        total += p.opacity * 5 + p.scale * 4
        total += STYLE_BONUS[p.style] * 3 + len(self.shapes) * 7
        return total // 2


def build_canvas(ident, width, height, tone):
    """Construct a validated-at-call-site base canvas."""
    if width < 1 or height < 1 or tone < 0 or tone > 255:
        raise ValueError("canvas invariant")
    return Canvas(ident=ident, width=width, height=height, tone=tone)


def pattern_name(canvas):
    """Return the style token used by compact reports."""
    return canvas.pattern.style if canvas.has_pattern() else "none"
