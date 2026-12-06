PLANETS = ("MARS", "EUROPA", "TITAN")
TYPES = ("HAB", "LAB", "MINE", "REACTOR", "FARM")


def parse_line(line):
    parts = line.strip().split()
    if not parts:
        return None, []
    return parts[0].upper(), parts[1:]


def parse_int(token, low, high):
    if token is None or token == "":
        return None
    text = token
    sign = 1
    if text[0] == "+":
        text = text[1:]
    elif text[0] == "-":
        sign = -1
        text = text[1:]
    if text == "" or not text.isdigit():
        return None
    value = sign * int(text)
    if value < low or value > high:
        return None
    return value


def valid_planet(token):
    name = token.upper() if token is not None else ""
    if name in PLANETS:
        return name
    return None


def valid_type(token):
    name = token.upper() if token is not None else ""
    if name in TYPES:
        return name
    return None


def require_args(args, count):
    return len(args) == count
