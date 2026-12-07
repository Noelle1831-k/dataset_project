"""Token parsing and validation helpers for the ScheduleSync protocol."""


def tokenize(line):
    stripped = line.strip()
    if not stripped:
        return None
    return stripped.split()


def parse_int(text, low, high):
    try:
        value = int(text)
    except (TypeError, ValueError):
        return None
    if value < low or value > high:
        return None
    return value


def parse_nonneg(text):
    return parse_int(text, 0, 10 ** 9)


def parse_positive(text):
    return parse_int(text, 1, 10 ** 9)


def parse_priority(text):
    return parse_int(text, 1, 5)


def valid_word(text, limit=32):
    if not text or len(text) > limit:
        return False
    for ch in text:
        if not (ch.isalnum() or ch in "_-."):
            return False
    return True


def parse_add(tokens):
    if len(tokens) not in (6, 7):
        return None
    ident = parse_positive(tokens[1])
    title = tokens[2]
    priority = parse_priority(tokens[3])
    start = parse_int(tokens[4], 0, 10000)
    duration = parse_int(tokens[5], 1, 1440)
    tag = tokens[6] if len(tokens) == 7 else "general"
    if None in (ident, priority, start, duration):
        return None
    if not valid_word(title) or not valid_word(tag):
        return None
    return (ident, title, priority, start, duration, tag)


def parse_update(tokens):
    if len(tokens) != 5:
        return None
    ident = parse_positive(tokens[1])
    priority = parse_priority(tokens[2])
    start = parse_int(tokens[3], 0, 10000)
    duration = parse_int(tokens[4], 1, 1440)
    if None in (ident, priority, start, duration):
        return None
    return (ident, priority, start, duration)


def parse_window(tokens, expected):
    if len(tokens) != expected:
        return None
    begin = parse_nonneg(tokens[1])
    end = parse_nonneg(tokens[2])
    if begin is None or end is None or begin > end:
        return None
    return (begin, end)
