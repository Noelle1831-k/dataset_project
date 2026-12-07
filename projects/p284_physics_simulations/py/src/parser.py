class ParseError(Exception):
    def __init__(self, code):
        super().__init__(code)
        self.code = code


def split_line(line):
    return line.strip().split()


def parse_int(text, low, high):
    if text is None or text == "":
        raise ParseError("SYNTAX")
    body = text[1:] if text[0] in "+-" else text
    if not body.isdigit():
        raise ParseError("SYNTAX")
    sign = -1 if text[0] == "-" else 1
    value = sign * int(body)
    if value < low or value > high:
        raise ParseError("RANGE")
    return value


def parse_id(text):
    if text is None or len(text) < 1 or len(text) > 32:
        raise ParseError("SYNTAX")
    for ch in text:
        if not (ch.isalnum() or ch == "_"):
            raise ParseError("SYNTAX")
    return text


def require_count(tokens, expected):
    if len(tokens) != expected:
        raise ParseError("SYNTAX")


def parse_env_args(tokens):
    require_count(tokens, 5)
    env_id = parse_id(tokens[0])
    width = parse_int(tokens[1], 1, 1000000)
    height = parse_int(tokens[2], 1, 1000000)
    gravity = parse_int(tokens[3], -1000, 1000)
    friction = parse_int(tokens[4], 0, 10000)
    return env_id, width, height, gravity, friction


def parse_body_args(tokens, env, low_x, high_x, low_y, high_y):
    require_count(tokens, 7)
    body_id = parse_id(tokens[1])
    mass = parse_int(tokens[2], 1, 1000)
    x = parse_int(tokens[3], low_x, high_x)
    y = parse_int(tokens[4], low_y, high_y)
    vx = parse_int(tokens[5], -100000, 100000)
    vy = parse_int(tokens[6], -100000, 100000)
    return body_id, mass, x, y, vx, vy


def parse_limit(text, maximum):
    return parse_int(text, 1, maximum)
