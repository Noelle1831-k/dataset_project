"""Line tokenization and primitive argument validation."""

DIRS = {"U": (-1, 0), "D": (1, 0), "L": (0, -1), "R": (0, 1)}


def split_line(line):
    parts = line.strip().split()
    return parts


def parse_int(text, low, high):
    try:
        value = int(text, 10)
    except (TypeError, ValueError):
        return None
    if value < low or value > high:
        return None
    return value


def parse_id(text):
    if not text or len(text) > 8:
        return None
    for ch in text:
        if not (("A" <= ch <= "Z") or ("0" <= ch <= "9") or ch == "_"):
            return None
    return text


def parse_dir(text):
    key = text.upper()
    return DIRS.get(key)


def parse_level(text):
    return parse_int(text, 1, 3)


def parse_top(text):
    return parse_int(text, 1, 50)


def route(parts):
    if not parts:
        return None
    cmd = parts[0].upper()
    if cmd == "QUIT":
        if len(parts) == 1:
            return ("QUIT", [])
        return None
    if cmd == "INIT":
        if len(parts) == 2:
            level = parse_level(parts[1])
            if level is not None:
                return ("INIT", [level])
        return None
    if cmd == "BLOCK":
        return route_block(parts)
    if cmd == "MOVE":
        if len(parts) == 2:
            delta = parse_dir(parts[1])
            if delta is not None:
                return ("MOVE", [parts[1].upper(), delta[0], delta[1]])
        return None
    if cmd == "UNDO":
        if len(parts) == 2:
            count = parse_int(parts[1], 1, 999)
            if count is not None:
                return ("UNDO", [count])
        return None
    if cmd == "STATE":
        return route_state(parts)
    if cmd == "STATS":
        if len(parts) == 1:
            return ("STATS", [])
        return None
    if cmd == "RANK":
        if len(parts) == 1:
            return ("RANK", [5])
        if len(parts) == 2:
            top = parse_top(parts[1])
            if top is not None:
                return ("RANK", [top])
        return None
    return None


def route_block(parts):
    if len(parts) < 3:
        return None
    action = parts[1].upper()
    if action == "ADD" and len(parts) == 7:
        bid = parse_id(parts[2])
        nums = [parse_int(parts[i], 0, 64) for i in range(3, 7)]
        if bid is None or any(x is None for x in nums):
            return None
        return ("BLOCK", ["ADD", bid, *nums])
    if action == "DEL" and len(parts) == 3:
        bid = parse_id(parts[2])
        if bid is not None:
            return ("BLOCK", ["DEL", bid])
    if action == "MOVE" and len(parts) == 5:
        bid = parse_id(parts[2])
        delta = parse_dir(parts[3])
        steps = parse_int(parts[4], 1, 9)
        if bid is not None and delta is not None and steps is not None:
            return ("BLOCK", ["MOVE", bid, parts[3].upper(), delta[0], delta[1], steps])
    return None


def route_state(parts):
    if len(parts) == 1:
        return ("STATE", ["ALL"])
    if len(parts) == 3 and parts[1].upper() == "BLOCK":
        bid = parse_id(parts[2])
        if bid is not None:
            return ("STATE", ["BLOCK", bid])
    if len(parts) == 4 and parts[1].upper() == "CELL":
        r = parse_int(parts[2], 0, 64)
        c = parse_int(parts[3], 0, 64)
        if r is not None and c is not None:
            return ("STATE", ["CELL", r, c])
    return None
