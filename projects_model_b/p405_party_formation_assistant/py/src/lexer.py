"""Line tokenizer: strict key=value decoding and int validation."""

ROLES = ("TANK", "HEALER", "DPS", "SUPPORT")
INT_MIN = -2147483648
INT_MAX = 2147483647


def decode_int(raw):
    """Decode a strict base-10 integer token, returning (ok, value)."""
    if raw is None or raw == "":
        return False, 0
    body = raw[1:] if raw[0] == "-" else raw
    if body == "":
        return False, 0
    for ch in body:
        if ch < "0" or ch > "9":
            return False, 0
    if len(body) > 11:
        return False, 0
    value = int(raw)
    if value < INT_MIN or value > INT_MAX:
        return False, 0
    return True, value


def valid_id(raw):
    """Ids are 1..16 chars of [A-Za-z0-9_]."""
    if raw is None or len(raw) < 1 or len(raw) > 16:
        return False
    for ch in raw:
        if ("a" <= ch <= "z") or ("A" <= ch <= "Z") or ("0" <= ch <= "9") or ch == "_":
            continue
        return False
    return True


def split_tokens(text):
    return text.split()


def parse_tokens(tokens):
    """Turn token list into (cmd, args, error). Error is None on success."""
    if not tokens:
        return "", {}, None
    cmd = tokens[0]
    if "=" in cmd:
        return "", {}, "ERR SYNTAX bare command expected"
    args = {}
    for tok in tokens[1:]:
        if "=" not in tok:
            return "", {}, "ERR SYNTAX arg=%s" % tok
        key, _, raw = tok.partition("=")
        if key == "" or raw == "":
            return "", {}, "ERR SYNTAX arg=%s" % tok
        if key in args:
            return "", {}, "ERR SYNTAX dup_key=%s" % key
        args[key] = raw
    return cmd, args, None


def parse_line(text):
    """Full line -> (cmd, args, error string or None)."""
    return parse_tokens(split_tokens(text))


def int_arg(args, key):
    """Fetch an integer argument -> (ok, value)."""
    if key not in args:
        return False, 0
    return decode_int(args[key])


def check_keys(args, allowed):
    """Reject unknown keys -> (ok, extra_key)."""
    for key in args:
        if key not in allowed:
            return False, key
    return True, ""


def role_arg(args):
    """Fetch the role argument -> (ok, role)."""
    role = args.get("role")
    if role is None or role not in ROLES:
        return False, ""
    return True, role
