"""Tokenizer and scalar validation helpers for the space utilizer CLI."""

MAX_NAME = 16
ERR_ARG = "ERR ARG"
ERR_ID = "ERR ID"
ERR_RANGE = "ERR RANGE"


def tokenize(line):
    parts = []
    for chunk in line.split():
        if chunk != "":
            parts.append(chunk)
    return parts


def valid_name(text):
    if text is None or len(text) == 0 or len(text) > MAX_NAME:
        return False
    head = text[0]
    if not (head.isascii() and head.isalnum()):
        return False
    pos = 1
    while pos < len(text):
        ch = text[pos]
        if ch.isascii() and (ch.isalnum() or ch == "_" or ch == "-"):
            pos += 1
            continue
        return False
    return True


def parse_int(text, low, high):
    if text is None or len(text) == 0 or len(text) > 9:
        return None
    digit = 0
    for ch in text:
        if ch < "0" or ch > "9":
            return None
        digit += 1
    if len(text) > 1 and text[0] == "0":
        return None
    value = int(text)
    if value < low or value > high:
        return None
    return value


def parse_room_args(parts):
    if len(parts) != 5:
        return None, ERR_ARG
    rid = parts[1]
    zone = parts[2]
    if not valid_name(rid) or not valid_name(zone):
        return None, ERR_ID
    capacity = parse_int(parts[3], 1, 100000)
    if capacity is None:
        return None, ERR_RANGE
    area = parse_int(parts[4], 1, 1000000)
    if area is None:
        return None, ERR_RANGE
    room = {"id": rid, "zone": zone, "capacity": capacity, "area": area}
    return room, None


def parse_occ_args(parts):
    if len(parts) != 3:
        return None, None, ERR_ARG
    rid = parts[1]
    if not valid_name(rid):
        return None, None, ERR_ID
    occupants = parse_int(parts[2], 0, 100000)
    if occupants is None:
        return None, None, ERR_RANGE
    return rid, occupants, None


def parse_id_args(parts, expect):
    if len(parts) != expect:
        return None, ERR_ARG
    rid = parts[1]
    if not valid_name(rid):
        return None, ERR_ID
    return rid, None
