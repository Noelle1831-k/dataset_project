MODES = ("PUBLIC", "RIDESHARE", "TAXI")
MAX_ID = 16
MAX_PLANS = 128
MAX_TRIPS = 128
MAX_HISTORY = 2048
MAX_LIMIT = 50


def tokenize(line):
    return line.strip().split()


def chars_valid(text):
    if not text:
        return False
    for ch in text:
        if ch.isalpha():
            continue
        if ch.isdigit():
            continue
        if ch == "_" or ch == "-":
            continue
        return False
    return True


def valid_id(text):
    return 0 < len(text) <= MAX_ID and chars_valid(text)


def parse_int(text, low, high):
    if text is None or text == "":
        return None
    body = text
    if body[0] == "-" or body[0] == "+":
        body = body[1:]
    if body == "":
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    try:
        value = int(text)
    except ValueError:
        return None
    if value < low or value > high:
        return None
    return value


def normalize_mode(text):
    if text is None:
        return None
    upper = text.upper()
    if upper == "ALL":
        return "ALL"
    if upper in MODES:
        return upper
    return None


def parse_limit(text):
    return parse_int(text, 1, MAX_LIMIT)


def split_compare(tokens):
    trip_id = tokens[1] if len(tokens) > 1 else None
    mode = None
    limit = 5
    if len(tokens) == 3:
        third = tokens[2]
        if third and (third[0].isdigit() or third[0] == "-" or third[0] == "+"):
            candidate = parse_limit(third)
            if candidate is None:
                return None, "LIMIT"
            limit = candidate
        else:
            mode = normalize_mode(third)
            if mode is None:
                return None, "MODE"
    elif len(tokens) == 4:
        mode = normalize_mode(tokens[2])
        if mode is None:
            return None, "MODE"
        candidate = parse_limit(tokens[3])
        if candidate is None:
            return None, "LIMIT"
        limit = candidate
    elif len(tokens) > 4:
        return None, "ARGS"
    return {"trip_id": trip_id, "mode": mode, "limit": limit}, None
