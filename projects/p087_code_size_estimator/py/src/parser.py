"""Tokenization and validation helpers for the code size estimator."""

LANGS = ("py", "js", "cpp", "c")
KINDS = ("core", "util", "test")
FIELDS = ("lang", "kind", "loc", "blank", "comment", "cplx")
METRICS = ("loc", "code", "blank", "comment", "cplx", "density", "risk")
NUM_LIMITS = {
    "loc": (1, 20000),
    "blank": (0, 20000),
    "comment": (0, 20000),
    "cplx": (0, 5000),
}
MAX_FILES = 200


def token_ok(value, max_len=24):
    if not value or len(value) > max_len:
        return False
    for ch in value:
        if ch.isalnum() or ch in "_-.":
            continue
        return False
    return True


def read_int(tok, lo, hi):
    if not tok:
        return "ARGS", None
    start = 1 if tok[0] == "-" else 0
    if start == len(tok):
        return "ARGS", None
    value = 0
    for ch in tok[start:]:
        if ch < "0" or ch > "9":
            return "ARGS", None
        value = value * 10 + (ord(ch) - 48)
        if value > 100000000:
            return "ARGS", None
    if start == 1:
        value = -value
    if value < lo or value > hi:
        return "RANGE", None
    return None, value


def parse_add(parts):
    if len(parts) != 8:
        return "ARGS", None
    fid, lang, kind = parts[1], parts[2], parts[3]
    if not token_ok(fid):
        return "ID", None
    if lang not in LANGS or kind not in KINDS:
        return "ENUM", None
    nums = []
    for pos, field in ((4, "loc"), (5, "blank"), (6, "comment"), (7, "cplx")):
        err, value = read_int(parts[pos], *NUM_LIMITS[field])
        if err:
            return err, None
        nums.append(value)
    data = {"id": fid, "lang": lang, "kind": kind}
    for field, value in zip(("loc", "blank", "comment", "cplx"), nums):
        data[field] = value
    return None, data


def parse_set(parts):
    if len(parts) != 4:
        return "ARGS", None
    fid, field, raw = parts[1], parts[2], parts[3]
    if not token_ok(fid):
        return "ID", None
    if field not in FIELDS:
        return "FIELD", None
    if field == "lang":
        if raw not in LANGS:
            return "ENUM", None
        value = raw
    elif field == "kind":
        if raw not in KINDS:
            return "ENUM", None
        value = raw
    else:
        err, value = read_int(raw, *NUM_LIMITS[field])
        if err:
            return err, None
    return None, (fid, field, value)


def parse_filter(parts, allow_empty=True):
    low = 1 if allow_empty else 2
    if len(parts) < low or len(parts) > 3:
        return "ARGS", None
    lang = parts[1] if len(parts) >= 2 else "*"
    kind = parts[2] if len(parts) >= 3 else "*"
    if lang != "*" and lang not in LANGS:
        return "ENUM", None
    if kind != "*" and kind not in KINDS:
        return "ENUM", None
    return None, (lang, kind)


def parse_rank(parts):
    if len(parts) != 3:
        return "ARGS", None
    err, k = read_int(parts[1], 1, 50)
    if err:
        return err, None
    metric = parts[2]
    if metric not in METRICS:
        return "ENUM", None
    return None, (k, metric)


def parse_count(parts):
    if len(parts) < 1 or len(parts) > 2:
        return "ARGS", None
    if len(parts) == 1:
        return None, 1
    return read_int(parts[1], 1, 100)


def parse_batch(parts):
    if len(parts) != 2:
        return "ARGS", None
    action = parts[1]
    if action not in ("BEGIN", "COMMIT", "ROLLBACK"):
        return "ARGS", None
    return None, action
