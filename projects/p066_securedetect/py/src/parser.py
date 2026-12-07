"""Tokenisation and strict scalar parsing for the SecureDetect protocol."""

THREAT_TYPES = ["MALWARE", "INTRUSION", "PHISHING", "DDOS", "EXFIL"]
STATUS_ACTIVE = "ACTIVE"
STATUS_MITIGATED = "MITIGATED"


def tokenize(line):
    tokens = []
    buf = ""
    for ch in line:
        if ch == " " or ch == "\t" or ch == "\r" or ch == "\n" or ch == "\v" or ch == "\f":
            if buf:
                tokens.append(buf)
                buf = ""
        else:
            buf += ch
    if buf:
        tokens.append(buf)
    return tokens


def parse_int(tok):
    if tok is None or tok == "":
        return None
    start = 0
    if tok[0] == "-":
        start = 1
    if start >= len(tok):
        return None
    for i in range(start, len(tok)):
        if tok[i] < "0" or tok[i] > "9":
            return None
    return int(tok)


def valid_id(tok):
    if tok is None or tok == "":
        return False
    return not tok.startswith("#")


def valid_type(tok):
    return tok in THREAT_TYPES


def valid_status(tok):
    return tok == STATUS_ACTIVE or tok == STATUS_MITIGATED


def severity_in_range(value):
    return value is not None and 1 <= value <= 5


def score_in_range(value):
    return value is not None and 0 <= value <= 1000
