"""Tokenizers, integer scanners and domain validators for SecurePort."""

PROTOS = ("TCP", "UDP")
ACTIONS = ("ALLOW", "BLOCK")
VERDICTS = ("OK", "DENY")
FIELDS = ("score", "action", "proto")
MAX_PORTS = 64
MAX_SCORE = 1000
MAX_BYTES = 1000000
PORT_MIN = 1
PORT_MAX = 65535


def tokenize(line):
    return line.strip().split()


def is_digit(ch):
    return "0" <= ch <= "9"


def is_alnum(ch):
    if "0" <= ch <= "9":
        return True
    if "a" <= ch <= "z":
        return True
    return "A" <= ch <= "Z"


def parse_int(text):
    body = text
    if body.startswith("+") or body.startswith("-"):
        body = body[1:]
    if not body:
        return None
    for ch in body:
        if not is_digit(ch):
            return None
    return int(text)


def valid_id(text):
    if text is None or len(text) == 0 or len(text) > 16:
        return False
    if not is_alnum(text[0]):
        return False
    return all(is_alnum(ch) or ch == "-" for ch in text)


def valid_proto(text):
    return text in PROTOS


def valid_action(text):
    return text in ACTIONS


def valid_verdict(text):
    return text in VERDICTS


def in_bounds(value, low, high):
    if value is None:
        return False
    return low <= value <= high


def port_in_range(value):
    return in_bounds(value, PORT_MIN, PORT_MAX)


def score_in_range(value):
    return in_bounds(value, 0, MAX_SCORE)


def bytes_in_range(value):
    return in_bounds(value, 0, MAX_BYTES)
