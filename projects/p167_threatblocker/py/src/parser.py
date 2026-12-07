"""Token and numeric parsing helpers for the ThreatBlocker line protocol."""


def split_tokens(line):
    return line.strip().split()


def parse_int(text):
    if text is None or text == "":
        return None
    start = 1 if text[0] in "+-" else 0
    if start >= len(text):
        return None
    index = start
    while index < len(text):
        if not text[index].isdigit():
            return None
        index += 1
    return int(text)


def parse_uint(text):
    value = parse_int(text)
    if value is None:
        return None
    if value < 0:
        return None
    return value


def parse_positive(text):
    value = parse_int(text)
    if value is None:
        return None
    if value <= 0:
        return None
    return value


def parse_name(text):
    if text is None or text == "":
        return None
    if len(text) > 24:
        return None
    index = 0
    while index < len(text):
        ch = text[index]
        if not (ch.isalnum() or ch in "_-."):
            return None
        index += 1
    return text


def in_range(text, low, high):
    value = parse_int(text)
    if value is None:
        return None
    if value < low or value > high:
        return None
    return value


def parse_payload(text):
    if text is None or text == "":
        return None
    segments = text.split(",")
    if len(segments) < 1 or len(segments) > 8:
        return None
    parsed = []
    for segment in segments:
        parts = segment.split(":")
        if len(parts) != 2:
            return None
        cat = in_range(parts[0], 1, 5)
        hits = parse_uint(parts[1])
        if cat is None or hits is None:
            return None
        parsed.append((cat, hits))
    return parsed
