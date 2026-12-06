"""Tokenisation and argument validation for the CyberDefender protocol."""

import re

ID_RE = re.compile(r"^[A-Za-z0-9_.\-]{1,32}$")
TAG_RE = re.compile(r"^[a-z][a-z0-9_]{0,15}$")


def tokenize(line):
    return line.split()


def parse_int(token):
    if token is None:
        return None
    try:
        value = int(token)
    except (TypeError, ValueError):
        return None
    return value


def parse_range(token, low, high):
    value = parse_int(token)
    if value is None or value < low or value > high:
        return None
    return value


def valid_id(text):
    return bool(ID_RE.match(text)) if text is not None else False


def valid_tag(text):
    return bool(TAG_RE.match(text)) if text is not None else False


def parse_sev_conf(sev_tok, conf_tok):
    sev = parse_int(sev_tok)
    conf = parse_int(conf_tok)
    if sev is None or conf is None:
        return None
    if sev < 1 or sev > 5 or conf < 0 or conf > 100:
        return None
    return (sev, conf)
