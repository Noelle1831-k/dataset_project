"""Token and integer parsing helpers for the TaskMaster protocol."""

MAX_ID = 1000000
MAX_DEADLINE = 100000
MAX_DURATION = 600
MAX_NAME = 20

def parse_int(text, low, high):
    if text is None or text == "":
        return None
    value = 0
    index = 0
    if text[0] == "-":
        return None
    if text[0] == "+":
        index = 1
        if index == len(text):
            return None
    while index < len(text):
        ch = text[index]
        if ch < "0" or ch > "9":
            return None
        value = value * 10 + (ord(ch) - 48)
        if value > high:
            return None
        index += 1
    if value < low or value > high:
        return None
    return value

def is_name(text):
    if len(text) == 0 or len(text) > MAX_NAME:
        return False
    for ch in text:
        if ch.isalnum():
            continue
        if ch != "_" and ch != "-":
            return False
    return True

def tokenize(line):
    stripped = line.strip()
    if stripped == "":
        return []
    return stripped.split()

def is_mode(text):
    return text in ("ALL", "PENDING", "SCHEDULED", "DONE", "URGENT")

def status_token(status):
    if status == 0:
        return "PENDING"
    if status == 1:
        return "SCHEDULED"
    return "DONE"
