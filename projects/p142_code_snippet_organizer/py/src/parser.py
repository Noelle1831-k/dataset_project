"""Strict token and primitive parsers shared by every command."""

import re

ID_RE = re.compile(r"^[A-Za-z0-9_-]{1,12}$")
LANG_RE = re.compile(r"^[A-Za-z0-9_-]{1,10}$")
TAG_RE = re.compile(r"^[A-Za-z0-9_-]{1,12}$")


def tokenize(line):
    stripped = line.strip()
    if not stripped:
        return []
    return stripped.split()


def parse_uint(token, upper):
    if not token or not token.isdigit():
        return None
    value = int(token)
    if value > upper:
        return None
    return value


def valid_id(value):
    return bool(ID_RE.match(value))


def valid_lang(value):
    return bool(LANG_RE.match(value))


def valid_tag(value):
    return bool(TAG_RE.match(value))


def parse_tags(token):
    if token == "-":
        return []
    parts = token.split(",")
    if len(parts) > 8:
        return None
    seen = set()
    for part in parts:
        if not valid_tag(part) or part in seen:
            return None
        seen.add(part)
    return sorted(parts)


def parse_size(token):
    value = parse_uint(token, 100000)
    if value is None or value < 1:
        return None
    return value


def parse_score(token):
    return parse_uint(token, 100)


def parse_bound(token):
    return parse_uint(token, 100000)


def parse_k(token):
    value = parse_uint(token, 100)
    if value is None or value < 1:
        return None
    return value


def parse_selector(token):
    if token == "*":
        return "*"
    if valid_lang(token) or valid_tag(token):
        return token
    return None


def tag_csv(tags):
    return ",".join(tags) if tags else "-"
