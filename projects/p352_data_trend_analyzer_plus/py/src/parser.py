"""Strict line tokenizer and command argument parser."""

import re

ID_RE = re.compile(r"^[A-Za-z0-9_-]{1,12}$")
NAME_RE = re.compile(r"^[A-Za-z0-9_.-]{1,20}$")
ARITY = {
    "CREATE": 2,
    "ADD": 3,
    "DEL": 2,
    "LIST": 0,
    "RANGE": 3,
    "STATS": 1,
    "TREND": 1,
    "FORECAST": 2,
    "RANK": 1,
    "UNDO": 0,
}


def tokenize(line):
    return line.strip().split()


def parse_int(text, low, high):
    if text is None or len(text) == 0 or len(text) > 12:
        return None
    body = text[1:] if text[0] in "+-" else text
    if len(body) == 0 or not body.isdigit():
        return None
    value = int(text, 10)
    if value < low or value > high:
        return None
    return value


def valid_id(text):
    return bool(ID_RE.fullmatch(text))


def valid_name(text):
    return bool(NAME_RE.fullmatch(text))


def error(code):
    return {"err": code}


def parse_line(line):
    parts = tokenize(line)
    if len(parts) == 0:
        return None
    cmd = parts[0]
    if cmd not in ARITY:
        return error("UNKNOWN")
    if len(parts) - 1 != ARITY[cmd]:
        return error("SYNTAX")
    out = {"cmd": cmd}
    if cmd in ("CREATE", "ADD", "DEL", "RANGE", "STATS", "TREND", "FORECAST"):
        if not valid_id(parts[1]):
            return error("ID")
        out["id"] = parts[1]
    if cmd == "CREATE":
        if not valid_name(parts[2]):
            return error("ARGS")
        out["label"] = parts[2]
    elif cmd == "ADD":
        x = parse_int(parts[2], 0, 10000)
        y = parse_int(parts[3], -1000000, 1000000)
        if x is None or y is None:
            return error("ARGS")
        out["x"] = x
        out["y"] = y
    elif cmd == "DEL":
        x = parse_int(parts[2], 0, 10000)
        if x is None:
            return error("ARGS")
        out["x"] = x
    elif cmd == "RANGE":
        lo = parse_int(parts[2], 0, 10000)
        hi = parse_int(parts[3], 0, 10000)
        if lo is None or hi is None:
            return error("ARGS")
        if lo > hi:
            return error("RANGE")
        out["lo"] = lo
        out["hi"] = hi
    elif cmd == "FORECAST":
        steps = parse_int(parts[2], 1, 100)
        if steps is None:
            return error("ARGS")
        out["steps"] = steps
    elif cmd == "RANK":
        k = parse_int(parts[1], 0, 100)
        if k is None:
            return error("ARGS")
        out["k"] = k
    return out
