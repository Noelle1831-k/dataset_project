import re

INT_RE = re.compile(r"-?[0-9]+")
MAX_IDENT = 32
MAX_EVENTS = 2048
MAX_RULES = 512
MAX_ALERTS = 8192
MAX_HISTORY = 4096


def tokenize(line):
    return line.split()


def parse_int(token, low, high):
    if token is None or INT_RE.fullmatch(token) is None:
        return None
    value = int(token)
    if value < low or value > high:
        return None
    return value


def parse_action(token):
    if token == "allow" or token == "deny":
        return token
    return None


def parse_ident(token):
    if token is None or len(token) < 1 or len(token) > MAX_IDENT:
        return None
    return token


def parse_severity(token):
    return parse_int(token, 1, 5)


def parse_port(token):
    return parse_int(token, 0, 65535)


def parse_bytes(token):
    return parse_int(token, 1, 1000000000)


def parse_threshold(token):
    return parse_int(token, 1, 1000000000)


def parse_range(token):
    return parse_int(token, 0, 1000000000)


def command_of(tokens):
    if not tokens:
        return ""
    return tokens[0]


def valid_event_action(token):
    return parse_action(token) is not None
