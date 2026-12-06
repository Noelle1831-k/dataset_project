CATEGORIES = ("MALWARE", "PHISH", "FIREWALL", "INTRUSION")
CATEGORY_WEIGHTS = {"MALWARE": 5, "PHISH": 4, "FIREWALL": 3, "INTRUSION": 2}
SOURCE_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789._-"


def parse_int(text):
    if not text:
        return None
    start = 1 if text[0] in "+-" else 0
    if start == len(text):
        return None
    for index in range(start, len(text)):
        if text[index] < "0" or text[index] > "9":
            return None
    return int(text)


def parse_source(text):
    if len(text) < 1 or len(text) > 32:
        return None
    for char in text:
        if char not in SOURCE_CHARS:
            return None
    return text


def parse_category(text, allow_all):
    upper = text.upper()
    if allow_all and upper == "ALL":
        return upper
    if upper in CATEGORY_WEIGHTS:
        return upper
    return None


def parse_record(args):
    if len(args) != 4:
        return None, "ARGS"
    record_id = parse_int(args[0])
    severity = parse_int(args[1])
    if record_id is None or severity is None:
        return None, "TYPE"
    if record_id < 1 or record_id > 1000000 or severity < 1 or severity > 100:
        return None, "RANGE"
    category = parse_category(args[2], False)
    if category is None:
        return None, "CAT"
    source = parse_source(args[3])
    if source is None:
        return None, "SRC"
    return {"id": record_id, "severity": severity, "category": category, "source": source}, None


def parse_id(args):
    if len(args) != 1:
        return None, "ARGS"
    value = parse_int(args[0])
    if value is None:
        return None, "TYPE"
    if value < 1 or value > 1000000:
        return None, "RANGE"
    return value, None


def parse_list(args):
    if len(args) != 3:
        return None, "ARGS"
    category = parse_category(args[0], True)
    if category is None:
        return None, "CAT"
    low = parse_int(args[1])
    high = parse_int(args[2])
    if low is None or high is None:
        return None, "TYPE"
    if low < 0 or high > 100 or low > high:
        return None, "RANGE"
    return (category, low, high), None


def parse_limit(args, maximum):
    if len(args) != 1:
        return None, "ARGS"
    value = parse_int(args[0])
    if value is None:
        return None, "TYPE"
    if value < 1 or value > maximum:
        return None, "RANGE"
    return value, None


def parse_capacity(args):
    if len(args) != 1:
        return None, "ARGS"
    value = parse_int(args[0])
    if value is None:
        return None, "TYPE"
    if value < 0 or value > 500:
        return None, "RANGE"
    return value, None
