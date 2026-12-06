"""Shared constants, numeric helpers and tokenization for the imaging CLI."""

MODALITIES = ["CT", "MRI", "XR", "US"]
FIELDS = ["area", "contrast", "margin", "count"]
TIERS = [
    (8000, "CRITICAL"),
    (6000, "HIGH"),
    (4000, "MODERATE"),
    (2000, "LOW"),
    (0, "MINIMAL"),
]

AREA_MIN = 1
AREA_MAX = 100000
BP_MIN = 0
BP_MAX = 10000
COUNT_MIN = 1
COUNT_MAX = 50
AGE_MIN = 0
AGE_MAX = 120


def parse_int(tok):
    """Parse a strictly signed decimal integer token; None when malformed."""
    if tok is None or tok == "":
        return None
    body = tok[1:] if tok[0] in "+-" else tok
    if body == "":
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    return int(tok)


def clamp(value, low, high):
    if value < low:
        return low
    if value > high:
        return high
    return value


def valid_region(tok):
    if tok is None or tok == "":
        return False
    for ch in tok:
        if not (ch.isalpha() or ch.isdigit() or ch == "_"):
            return False
    return True


def tier_of(sev_bp):
    for floor, name in TIERS:
        if sev_bp >= floor:
            return name
    return "MINIMAL"


def severity_bp(area, contrast, margin, count):
    base = area * 3 + contrast * 2 + margin * 4
    unit = base // 10
    scaled = unit * count
    return clamp(scaled, 0, BP_MAX)


def is_malignant(area, contrast, margin):
    return 1 if contrast >= 7000 and margin <= 2500 and area >= 500 else 0


def tokenize(line):
    """Split on whitespace and drop empty pieces without regex."""
    out = []
    cur = ""
    for ch in line:
        if ch in " \t\r\n\v\f":
            if cur != "":
                out.append(cur)
                cur = ""
        else:
            cur += ch
    if cur != "":
        out.append(cur)
    return out
