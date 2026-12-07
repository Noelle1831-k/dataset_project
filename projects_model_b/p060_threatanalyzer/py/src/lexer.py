"""Token, field and strict integer decoding helpers."""
import re

class LexError(Exception):
    pass

def tokenize(line):
    return line.strip().split()

def split_fields(tokens):
    fields = {}
    for token in tokens:
        if token.count("=") != 1:
            raise LexError("syntax")
        key, value = token.split("=", 1)
        if not key or not value or key in fields:
            raise LexError("syntax")
        fields[key] = value
    return fields

def parse_int(text, low, high):
    if not re.fullmatch(r"-?[0-9]+", text):
        raise LexError("value")
    value = int(text)
    if value < low or value > high:
        raise LexError("value")
    return value

def parse_id(text):
    if not re.fullmatch(r"T[0-9]{1,6}", text):
        raise LexError("value")
    return text

def comparison(token):
    match = re.fullmatch(r"([a-z]+)(>=|<=|>|<|=)(.+)", token)
    if not match:
        raise LexError("syntax")
    return match.group(1), match.group(2), match.group(3)
