"""Office conversion entities and scoring rules."""
KINDS = {"doc": ("docx", "pdf"), "sheet": ("xlsx", "csv"),
         "slide": ("pptx", "pdf"), "image": ("png", "jpg")}
FORMATS = ("docx", "pdf", "xlsx", "csv", "pptx", "png", "jpg")
STATUSES = ("queued", "converted", "failed")
PROFILES = {"fast": -80, "balanced": 0, "quality": 120}
BASE_SCORE = {"doc": 800, "sheet": 850, "slide": 780, "image": 900}


def valid_kind(kind):
    return kind in KINDS


def valid_format(kind, fmt):
    """A source and destination must belong to the record kind."""
    return kind in KINDS and fmt in KINDS[kind]


def build_record(ident, kind, src, dst, size, priority):
    return {"id": ident, "kind": kind, "src": src, "dst": dst,
            "size": size, "priority": priority, "status": "queued",
            "score": 0, "attempts": 0}


def compute_score(kind, size, profile):
    """Calculate an exact clamped quality score in 0..1000."""
    efficiency = 100 - size // 1000
    if efficiency < 0:
        efficiency = 0
    total = BASE_SCORE[kind] + PROFILES[profile] + efficiency
    if total < 0:
        return 0
    if total > 1000:
        return 1000
    return total
