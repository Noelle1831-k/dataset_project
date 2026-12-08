"""Image entities, mode invariants and integer-only resize geometry."""
from dataclasses import dataclass

from lexer import FORMATS, MODES

MAX_DIM = 20000


@dataclass
class ImageRecord:
    """A registered source image and its latest planned output size."""
    ident: str
    width: int
    height: int
    fmt: str
    mode: str
    out_w: int = 0
    out_h: int = 0
    resized: bool = False

    def effective_size(self):
        """Return planned dimensions, or the source dimensions before resize."""
        if self.out_w > 0 and self.out_h > 0:
            return self.out_w, self.out_h
        return self.width, self.height

    def area(self):
        """Effective pixel area used by ranking and reporting."""
        width, height = self.effective_size()
        return width * height

    def to_state(self):
        """Serialize the record for an in-memory journal snapshot."""
        return [self.ident, self.width, self.height, self.fmt, self.mode,
                self.out_w, self.out_h, 1 if self.resized else 0]

    @classmethod
    def from_state(cls, state):
        """Rebuild a record from a journal snapshot row."""
        return cls(state[0], state[1], state[2], state[3], state[4],
                   state[5], state[6], bool(state[7]))


def build_record(ident, width, height, fmt, mode):
    """Validate invariants and create a new image entity."""
    if not (1 <= width <= MAX_DIM and 1 <= height <= MAX_DIM):
        return None
    if fmt not in FORMATS or mode not in MODES:
        return None
    return ImageRecord(ident, width, height, fmt, mode)


def compute_resize(record, target_w, target_h):
    """Compute output dimensions with basis-point FIT scaling and floor division."""
    if record.mode == "STRETCH" or record.mode == "CROP":
        return target_w, target_h
    scale_w = target_w * 10000 // record.width
    scale_h = target_h * 10000 // record.height
    scale = scale_w if scale_w < scale_h else scale_h
    out_w = record.width * scale // 10000
    out_h = record.height * scale // 10000
    return max(1, out_w), max(1, out_h)
