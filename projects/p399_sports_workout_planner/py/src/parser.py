"""Token validation helpers shared by the planner command layer."""

SPORTS = ("RUN", "CYCLE", "STRENGTH", "SWIM", "HIIT")
GOALS = ("CUT", "BULK", "ENDURANCE", "RECOVERY")
TYPES = ("STRENGTH", "CARDIO", "MOBILITY")


def split_line(line):
    text = line.strip()
    if not text:
        return []
    return text.split()


def parse_int(token):
    if token is None or token == "":
        return None
    body = token
    if body[0] in ("+", "-"):
        body = body[1:]
    if not body or not body.isdigit():
        return None
    try:
        return int(token, 10)
    except ValueError:
        return None


def in_range(token, low, high):
    value = parse_int(token)
    if value is None or value < low or value > high:
        return None
    return value


def parse_id(token):
    if token is None or len(token) < 1 or len(token) > 16:
        return None
    for ch in token:
        if not (("A" <= ch <= "Z") or ("0" <= ch <= "9") or ch in ("_", "-")):
            return None
    return token


def parse_choice(token, choices):
    if token not in choices:
        return None
    return token


def parse_query_mode(tokens):
    if len(tokens) < 2:
        return None, None
    mode = tokens[1]
    if mode == "LIST":
        if len(tokens) == 2:
            return mode, []
        if len(tokens) == 3:
            kind = parse_choice(tokens[2], TYPES)
            if kind is None:
                return mode, "BAD_TYPE"
            return mode, [kind]
        return mode, "SYNTAX"
    if mode == "TOP":
        if len(tokens) != 3:
            return mode, "SYNTAX"
        return mode, []
    if mode in ("STATS", "TIPS"):
        if len(tokens) != 2:
            return mode, "SYNTAX"
        return mode, []
    return mode, "BAD_QUERY"
