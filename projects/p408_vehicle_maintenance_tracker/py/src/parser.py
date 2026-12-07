"""Strict tokenizer and integer-first argument validation."""

ID_MAX = 20
MILE_CAP = 2000000000
SERVICE_TYPES = ("OIL", "TIRE", "BRAKE", "INSPECT")


def split_line(line):
    return line.strip().split()


def valid_id(text):
    if len(text) == 0 or len(text) > ID_MAX:
        return False
    for ch in text:
        if not (48 <= ord(ch) <= 57 or 65 <= ord(ch) <= 90 or
                97 <= ord(ch) <= 122 or ch == "_" or ch == "-"):
            return False
    return True


def parse_int(text):
    if len(text) == 0:
        return None
    pos = 0
    sign = 1
    if text[0] == "-":
        sign = -1
        pos = 1
    elif text[0] == "+":
        pos = 1
    if pos == len(text):
        return None
    value = 0
    while pos < len(text):
        ch = text[pos]
        if ch < "0" or ch > "9":
            return None
        value = value * 10 + (ord(ch) - 48)
        pos += 1
    return sign * value


def integer(text, low, high):
    value = parse_int(text)
    if value is None:
        return None, "INT"
    if value < low or value > high:
        return None, "RANGE"
    return value, None


def parse_command(tokens):
    if len(tokens) == 0:
        return None, None
    cmd = tokens[0]
    if cmd == "QUIT":
        if len(tokens) != 1:
            return "ERR", "ARGS"
        return "QUIT", None
    if cmd == "ADD":
        if len(tokens) != 4:
            return "ERR", "ARGS"
        if not valid_id(tokens[1]):
            return "ERR", "ID"
        interval, err = integer(tokens[2], 1, 1000000)
        if err is not None:
            return "ERR", err
        odo, err = integer(tokens[3], 0, MILE_CAP)
        if err is not None:
            return "ERR", err
        return cmd, {"vid": tokens[1], "interval": interval, "odometer": odo}
    if cmd == "SERVICE":
        if len(tokens) != 5:
            return "ERR", "ARGS"
        if not valid_id(tokens[1]):
            return "ERR", "ID"
        mileage, err = integer(tokens[2], 0, MILE_CAP)
        if err is not None:
            return "ERR", err
        cost, err = integer(tokens[3], 0, 1000000000)
        if err is not None:
            return "ERR", err
        if tokens[4] not in SERVICE_TYPES:
            return "ERR", "TYPE"
        return cmd, {"vid": tokens[1], "mileage": mileage,
                     "cost": cost, "stype": tokens[4]}
    if cmd == "DRIVE":
        if len(tokens) != 3:
            return "ERR", "ARGS"
        if not valid_id(tokens[1]):
            return "ERR", "ID"
        miles, err = integer(tokens[2], 1, 1000000000)
        if err is not None:
            return "ERR", err
        return cmd, {"vid": tokens[1], "miles": miles}
    if cmd == "DUE":
        if len(tokens) != 2:
            return "ERR", "ARGS"
        window, err = integer(tokens[1], 0, MILE_CAP)
        if err is not None:
            return "ERR", err
        return cmd, {"window": window}
    if cmd == "HIST":
        if len(tokens) != 2:
            return "ERR", "ARGS"
        if not valid_id(tokens[1]):
            return "ERR", "ID"
        return cmd, {"vid": tokens[1]}
    if cmd == "RANK":
        if len(tokens) != 2:
            return "ERR", "ARGS"
        top, err = integer(tokens[1], 1, 1000)
        if err is not None:
            return "ERR", err
        return cmd, {"top": top}
    if cmd == "UNDO":
        if len(tokens) != 1:
            return "ERR", "ARGS"
        return cmd, {}
    return "ERR", "CMD"
