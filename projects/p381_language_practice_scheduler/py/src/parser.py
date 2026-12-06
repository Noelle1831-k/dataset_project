"""Tokenizing and argument validation helpers for the scheduler protocol."""
import re

MAX_ID_LEN = 32
MAX_SKILL_LEN = 24
MAX_MINUTES = 1440
MAX_PRIORITY = 5
MAX_BUDGET = 100000
MAX_TOP_K = 100

ID_PATTERN = re.compile(r"^[A-Za-z0-9_-]+$")
SKILL_PATTERN = re.compile(r"^[A-Za-z]+$")


def is_blank(line):
    return len(line.strip()) == 0


def tokenize(line):
    return line.strip().split()


def numeric_body(token):
    if token is None or len(token) == 0:
        return None
    head = token[1] if token[0] in "+-" else token
    if len(head) == 0 or not head.isdigit():
        return None
    return int(token)


def parse_int(token, low, high):
    if token is None:
        return None
    value = numeric_body(token)
    if value is None or value < low or value > high:
        return None
    return value


def valid_id(token):
    if token is None or len(token) > MAX_ID_LEN:
        return False
    return len(token) > 0 and ID_PATTERN.match(token) is not None


def valid_skill(token):
    if token is None or len(token) > MAX_SKILL_LEN:
        return False
    return len(token) > 0 and SKILL_PATTERN.match(token) is not None


def parse_add(tokens):
    if len(tokens) != 5:
        return ("ERR SYNTAX", None)
    if not valid_id(tokens[1]) or not valid_skill(tokens[2]):
        return ("ERR ARG", None)
    minutes = parse_int(tokens[3], 1, MAX_MINUTES)
    if minutes is None:
        return ("ERR RANGE", None)
    priority = parse_int(tokens[4], 1, MAX_PRIORITY)
    if priority is None:
        return ("ERR RANGE", None)
    return (None, (tokens[1], tokens[2], minutes, priority))


def parse_log(tokens):
    if len(tokens) != 3:
        return ("ERR SYNTAX", None)
    if not valid_id(tokens[1]):
        return ("ERR ARG", None)
    minutes = parse_int(tokens[2], 1, MAX_MINUTES)
    if minutes is None:
        return ("ERR RANGE", None)
    return (None, (tokens[1], minutes))


def parse_upd(tokens):
    if len(tokens) != 4:
        return ("ERR SYNTAX", None)
    if not valid_id(tokens[1]):
        return ("ERR ARG", None)
    minutes = parse_int(tokens[2], 1, MAX_MINUTES)
    priority = parse_int(tokens[3], 1, MAX_PRIORITY)
    if minutes is None or priority is None:
        return ("ERR RANGE", None)
    return (None, (tokens[1], minutes, priority))


def parse_del(tokens):
    if len(tokens) != 2:
        return ("ERR SYNTAX", None)
    if not valid_id(tokens[1]):
        return ("ERR ARG", None)
    return (None, tokens[1])


def parse_query(tokens):
    if len(tokens) == 2:
        if not valid_skill(tokens[1]):
            return ("ERR ARG", None)
        return (None, (tokens[1], 1))
    if len(tokens) == 3:
        if not valid_skill(tokens[1]):
            return ("ERR ARG", None)
        floor = parse_int(tokens[2], 1, MAX_PRIORITY)
        if floor is None:
            return ("ERR RANGE", None)
        return (None, (tokens[1], floor))
    return ("ERR SYNTAX", None)


def parse_plan(tokens):
    if len(tokens) != 2:
        return ("ERR SYNTAX", None)
    budget = parse_int(tokens[1], 0, MAX_BUDGET)
    if budget is None:
        return ("ERR RANGE", None)
    return (None, budget)


def parse_rank(tokens):
    if len(tokens) != 2:
        return ("ERR SYNTAX", None)
    top_k = parse_int(tokens[1], 1, MAX_TOP_K)
    if top_k is None:
        return ("ERR RANGE", None)
    return (None, top_k)
