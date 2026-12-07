"""State-changing operations and their validation rules."""

from parser import is_token, parse_int
from store import Entry, fingerprint, score_password

MAX_ID = 1000000


def add_account(vault, history, tokens):
    if len(tokens) != 5:
        return "ERR SYNTAX"
    ident = parse_int(tokens[1], 1, MAX_ID)
    if ident is None or not is_token(tokens[2]) or not is_token(tokens[3]):
        return "ERR ARG"
    if not is_token(tokens[4]):
        return "ERR ARG"
    if vault.contains(ident):
        return "ERR DUP_ID"
    entry = Entry(ident, tokens[2], tokens[3], tokens[4])
    history.record(ident, None)
    vault.put(entry)
    return f"OK ADD {ident} {entry.score}"


def update_account(vault, history, tokens):
    if len(tokens) != 4:
        return "ERR SYNTAX"
    ident = parse_int(tokens[1], 1, MAX_ID)
    if ident is None or not is_token(tokens[3]):
        return "ERR ARG"
    old = vault.get(ident)
    if old is None:
        return "ERR NOT_FOUND"
    field = tokens[2]
    if field not in ("service", "user", "password"):
        return "ERR FIELD"
    replacement = Entry(old.id, old.service, old.username, old.password)
    if field == "service":
        replacement.service = tokens[3]
    elif field == "user":
        replacement.username = tokens[3]
    else:
        replacement.password = tokens[3]
        replacement.score = score_password(tokens[3])
        replacement.fingerprint = fingerprint(tokens[3])
    history.record(ident, old)
    vault.put(replacement)
    return f"OK UPDATE {ident} {replacement.score}"


def delete_account(vault, history, tokens):
    if len(tokens) != 2:
        return "ERR SYNTAX"
    ident = parse_int(tokens[1], 1, MAX_ID)
    if ident is None:
        return "ERR ARG"
    old = vault.get(ident)
    if old is None:
        return "ERR NOT_FOUND"
    history.record(ident, old)
    vault.remove(ident)
    return f"OK DEL {ident}"
