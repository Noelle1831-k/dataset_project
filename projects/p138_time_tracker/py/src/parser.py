"""Tokenizing and integer validation helpers for the Time Tracker CLI."""

MAX_TS = 1000000
MAX_BUDGET = 1000000
MAX_NAME = 16
NAME_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-"


def tokenize(line):
    return [part for part in line.replace("\t", " ").strip().split(" ") if part]


def to_int(text):
    if not text:
        return None
    sign = 1
    body = text
    if body[0] == "-":
        sign = -1
        body = body[1:]
    elif body[0] == "+":
        body = body[1:]
    if not body:
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    return sign * int(body)


def parse_int(text, low, high):
    value = to_int(text)
    if value is None:
        return (False, 0, "ERR TYPE")
    if value < low or value > high:
        return (False, 0, "ERR RANGE")
    return (True, value, "")


def parse_id(text):
    return parse_int(text, 1, MAX_TS)


def valid_name(text):
    if len(text) < 1 or len(text) > MAX_NAME:
        return False
    for ch in text:
        if ch not in NAME_CHARS:
            return False
    return True


def split_command(tokens):
    if not tokens:
        return ("", [])
    return (tokens[0], tokens[1:])
