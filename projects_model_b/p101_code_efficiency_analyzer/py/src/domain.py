"""Domain entities, closed vocabularies and the integer efficiency model."""

from dataclasses import dataclass

LANGS = ("PY", "JS", "CPP", "C")
CLASSES = ("LINEAR", "LOGLINEAR", "QUADRATIC", "CUBIC", "EXPONENTIAL")
FIELDS = ("time", "space", "loops", "depth")
VERDICTS = ("OPTIMAL", "GOOD", "FAIR", "POOR", "CRITICAL")

ID_MIN, ID_MAX = 1, 99999
TIME_MIN, TIME_MAX = 1, 2_000_000_000
SPACE_MIN, SPACE_MAX = 0, 1_000_000_000
LOOPS_MIN, LOOPS_MAX = 0, 12
DEPTH_MIN, DEPTH_MAX = 0, 32

FIELD_BOUNDS = {
    "time": (TIME_MIN, TIME_MAX),
    "space": (SPACE_MIN, SPACE_MAX),
    "loops": (LOOPS_MIN, LOOPS_MAX),
    "depth": (DEPTH_MIN, DEPTH_MAX),
}

CLASS_EDGES = ((1_024, "LINEAR"), (32_768, "LOGLINEAR"), (262_144, "QUADRATIC"),
               (2_097_152, "CUBIC"))


@dataclass
class Record:
    """One analysed snippet; `seq` is the immutable registration order."""

    rid: int
    lang: str
    time: int
    space: int
    loops: int
    depth: int
    seq: int

    def clone(self):
        """Return an independent copy so journal snapshots never alias."""
        return Record(self.rid, self.lang, self.time, self.space,
                      self.loops, self.depth, self.seq)

    def total_units(self):
        """Abstract operations plus storage units, exact integer sum."""
        return self.time + self.space


def classify(ops):
    """Bucket an operation count into a complexity class name."""
    for edge, name in CLASS_EDGES:
        if ops <= edge:
            return name
    return "EXPONENTIAL"


def penalties(record):
    """Four saturating non-negative penalty components."""
    pen_time = min(4_000, (record.time * 4_000) // (record.time + 4_096))
    pen_space = min(3_000, (record.space * 3_000) // (record.space + 2_048))
    pen_loops = min(1_200, record.loops * 150)
    pen_depth = min(1_200, record.depth * 75)
    return pen_time, pen_space, pen_loops, pen_depth


def efficiency(record):
    """Efficiency basis points in 0..10000; larger is better."""
    total_penalty = sum(penalties(record))
    score = 10_000 - total_penalty
    return score if score > 0 else 0


def verdict(score):
    """Map basis points onto the advisory verdict vocabulary."""
    if score >= 8_500:
        return "OPTIMAL"
    if score >= 6_500:
        return "GOOD"
    if score >= 4_000:
        return "FAIR"
    if score > 0:
        return "POOR"
    return "CRITICAL"


def build_record(rid, lang, time, space, loops, depth, seq):
    """Validate invariants and materialise a record."""
    if not ID_MIN <= rid <= ID_MAX:
        raise ValueError("id")
    if lang not in LANGS:
        raise ValueError("lang")
    for name, value in (("time", time), ("space", space),
                        ("loops", loops), ("depth", depth)):
        low, high = FIELD_BOUNDS[name]
        if not low <= value <= high:
            raise ValueError(name)
    return Record(rid, lang, time, space, loops, depth, seq)
