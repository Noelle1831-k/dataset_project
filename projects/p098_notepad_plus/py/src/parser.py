MAX_INT = 2147483647


def strip_eol(raw):
    if raw.endswith("\n"):
        raw = raw[:-1]
    if raw.endswith("\r"):
        raw = raw[:-1]
    return raw


def line_blank(line):
    return line.strip() == ""


def split_head(line, count):
    pos = 0
    size = len(line)
    while pos < size and line[pos] in " \t":
        pos += 1
    fields = []
    while len(fields) < count:
        if pos >= size:
            return None
        start = pos
        while pos < size and line[pos] not in " \t":
            pos += 1
        fields.append(line[start:pos])
        if len(fields) < count:
            while pos < size and line[pos] in " \t":
                pos += 1
    if pos < size:
        pos += 1
    return fields, line[pos:]


def parse_uint(token):
    if not token:
        return None
    for ch in token:
        if ch < "0" or ch > "9":
            return None
    value = int(token)
    if value > MAX_INT:
        return None
    return value


def fixed_fields(line, count):
    parsed = split_head(line, count)
    if parsed is None:
        return None
    fields, rest = parsed
    if rest.strip() != "":
        return None
    return fields
