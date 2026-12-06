import re

INT_RE = re.compile(r"^[+-]?\d+$")
TERM_RE = re.compile(r"^[A-Za-z0-9_-]+$")
MAX_INT = 1000000000

def split_args(line):
    return line.strip().split()

def parse_int(text):
    if not INT_RE.fullmatch(text):
        return None
    try:
        value = int(text)
    except ValueError:
        return None
    if value < -MAX_INT or value > MAX_INT:
        return None
    return value

def in_range(value, low, high):
    return value is not None and low <= value <= high

def valid_term(text):
    return bool(TERM_RE.fullmatch(text)) and len(text) <= 32

def require_argc(args, count):
    return len(args) == count
