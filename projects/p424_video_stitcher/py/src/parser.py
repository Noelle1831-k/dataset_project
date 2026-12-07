"""Line tokenizer and strict numeric/argument validation helpers."""

MAX_INT = 2147483647
MIN_INT = 0


def tokenize(line):
    parts = line.strip().split()
    if not parts:
        return []
    return parts


def parse_uint(text, lo=0, hi=MAX_INT):
    """Parse a non-negative decimal integer strictly. Returns None on failure."""
    if not text:
        return None
    if not text.isdigit():
        return None
    if len(text) > 12:
        return None
    value = int(text)
    if value < lo or value > hi:
        return None
    return value


def parse_dur(text):
    return parse_uint(text, 1, 600000)


def parse_tier(text):
    return parse_uint(text, 0, 4)


def parse_trans(text):
    return parse_uint(text, 0, 3)


def is_ident(text):
    if not text or len(text) > 16:
        return False
    for ch in text:
        if ch.isalnum():
            continue
        if ch == "_":
            continue
        return False
    return True


def need_argc(args, count):
    return len(args) == count


def err(code):
    return "ERR " + code


def parse_clip_record(fields):
    """Validate a 5-token clip record -> tuple or error code string."""
    if len(fields) < 5:
        return "ARGS"
    cid, src, dur_s, tier_s, trans_s = fields[0], fields[1], fields[2], fields[3], fields[4]
    if not is_ident(cid) or not is_ident(src):
        return "NUM"
    dur = parse_dur(dur_s)
    if dur is None:
        return "NUM"
    tier = parse_tier(tier_s)
    if tier is None:
        return "NUM"
    trans = parse_trans(trans_s)
    if trans is None:
        return "NUM"
    return (cid, src, dur, tier, trans)


def parse_slice_args(args):
    """Parse optional LIST slice args. Returns (from, count) or error code."""
    if len(args) == 0:
        return (0, -1)
    if len(args) != 2:
        return "ARGS"
    start = parse_uint(args[0], 0, MAX_INT)
    count = parse_uint(args[1], 0, MAX_INT)
    if start is None or count is None:
        return "NUM"
    return (start, count)
