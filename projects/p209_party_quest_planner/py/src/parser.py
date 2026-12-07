"""Line tokenizer and scalar validation helpers for the planner CLI."""

import re

NAME_RE = re.compile(r"^[A-Za-z_][A-Za-z0-9_]{0,23}$")
TAG_RE = re.compile(r"^[A-Za-z][A-Za-z0-9_]{0,15}$")
ROLES = ("TANK", "HEAL", "DPS", "SCOUT")

MAX_ID = 1000000
MAX_POWER = 1000
MAX_DIFFICULTY = 100
MAX_DEADLINE = 1000000
MAX_TICKS = 1000
INT_LIMIT = 1000000000


def tokenize(line):
    """Split one raw input line into whitespace separated tokens."""
    return line.strip().split()


def parse_int(text):
    """Strict signed integer parser; returns None when the token is invalid."""
    if not text:
        return None
    start = 1 if text[0] == "-" else 0
    if start >= len(text):
        return None
    digits = 0
    for i in range(start, len(text)):
        ch = text[i]
        if ch < "0" or ch > "9":
            return None
        digits += 1
    if digits > 10:
        return None
    value = int(text)
    if value < -INT_LIMIT or value > INT_LIMIT:
        return None
    return value


def valid_name(text):
    return NAME_RE.match(text) is not None


def valid_tag(text):
    return TAG_RE.match(text) is not None


def role_index(text):
    upper = text.upper()
    for i in range(len(ROLES)):
        if ROLES[i] == upper:
            return i
    return -1


def in_range(value, low, high):
    return value is not None and low <= value <= high
