"""Line tokenization and strict field validation for FriendMatch."""
import re

ID_RE = re.compile(r"[A-Za-z0-9][A-Za-z0-9_-]{0,15}$")
WORD_RE = re.compile(r"[A-Za-z][A-Za-z0-9_-]{0,15}$")
TAG_RE = re.compile(r"[a-z0-9][a-z0-9_-]{0,11}$")


def tokenize(line):
    return line.strip().split()


def parse_int(token):
    if token is None:
        return None
    text = token.strip()
    if not text:
        return None
    start = 0
    if text[0] in "+-":
        start = 1
    if start >= len(text):
        return None
    for ch in text[start:]:
        if ch < "0" or ch > "9":
            return None
    value = int(text)
    if value < -1000000 or value > 1000000:
        return None
    return value


def parse_id(token):
    if token is None or ID_RE.fullmatch(token) is None:
        return None
    return token


def parse_word(token):
    if token is None or WORD_RE.fullmatch(token) is None:
        return None
    return token


def parse_interests(text, limit=6):
    if text is None or text == "":
        return None
    raw_parts = text.split(",")
    if len(raw_parts) < 1 or len(raw_parts) > limit:
        return None
    tags = []
    seen = set()
    for raw in raw_parts:
        if raw == "":
            return None
        tag = raw.lower()
        if TAG_RE.fullmatch(tag) is None:
            return None
        if tag in seen:
            return None
        seen.add(tag)
        tags.append(tag)
    return tags


def contains_interest(profile, tag):
    return tag in profile["interests"]


def normalize_city(token):
    city = parse_word(token)
    if city is None:
        return None
    return city.lower()
