"""Tokenizer, integer parsing and validation helpers for the line protocol."""

LANGS = ("py", "js", "c", "cpp")
BRACES = ("knr", "allman")
MAX_ID = 16


def split_head(line):
    """Split the first whitespace-delimited token from the raw line."""
    s = line.rstrip("\r\n")
    i = 0
    n = len(s)
    while i < n and s[i] in " \t":
        i += 1
    j = i
    while j < n and s[j] not in " \t":
        j += 1
    rest = s[j:]
    while rest[:1] in (" ", "\t"):
        rest = rest[1:]
    return s[i:j], rest


def split_args(line):
    """Return (command, arg1, verbatim tail after arg1)."""
    s = line.rstrip("\r\n")
    i = 0
    n = len(s)
    while i < n and s[i] in " \t":
        i += 1
    j = i
    while j < n and s[j] not in " \t":
        j += 1
    cmd = s[i:j]
    k = j
    while k < n and s[k] in " \t":
        k += 1
    m = k
    while m < n and s[m] not in " \t":
        m += 1
    arg = s[k:m]
    t = m
    if t < n and s[t] in " \t":
        t += 1
    return cmd, arg, s[t:]


def take_token(rest):
    """Pop one token and return the remaining argument string."""
    s = rest
    i = 0
    n = len(s)
    while i < n and s[i] in " \t":
        i += 1
    j = i
    while j < n and s[j] not in " \t":
        j += 1
    tail = s[j:]
    while tail[:1] in (" ", "\t"):
        tail = tail[1:]
    return s[i:j], tail


def parse_int(tok):
    """Strict base-10 parser: returns (ok, signed value)."""
    if not tok or len(tok) > 9:
        return (False, 0)
    i = 0
    neg = False
    if tok[0] in "+-":
        neg = tok[0] == "-"
        i = 1
    if i >= len(tok):
        return (False, 0)
    val = 0
    while i < len(tok):
        ch = tok[i]
        if ch < "0" or ch > "9":
            return (False, 0)
        val = val * 10 + (ord(ch) - 48)
        i += 1
    if neg:
        val = -val
    return (True, val)


def valid_id(s):
    """Identifiers are 1..16 alphanumerics, '_' or '-'."""
    if not s or len(s) > MAX_ID:
        return False
    for ch in s:
        if not (ch.isalnum() or ch == "_" or ch == "-"):
            return False
    return True


def collapse_ws(s):
    """Collapse blank runs outside double-quoted strings."""
    out = []
    in_str = False
    prev_space = False
    for ch in s:
        if ch == '"':
            in_str = not in_str
            out.append(ch)
            prev_space = False
        elif ch in " \t" and not in_str:
            if not prev_space and out:
                out.append(" ")
            prev_space = True
        else:
            out.append(ch)
            prev_space = False
    return "".join(out).strip()


def count_braces(s):
    """Count open/close braces outside string literals."""
    opens = 0
    closes = 0
    in_str = False
    escape = False
    for ch in s:
        if escape:
            escape = False
            continue
        if ch == "\\" and in_str:
            escape = True
        elif ch == '"':
            in_str = not in_str
        elif not in_str:
            if ch == "{":
                opens += 1
            elif ch == "}":
                closes += 1
    return opens, closes


def valid_lang(s):
    return s in LANGS


def valid_brace(s):
    return s in BRACES
