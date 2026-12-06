"""Create, update and delete transitions with strict domain validation."""

from parser import valid_token, parse_int, in_range, ID_MAX, NAME_MAX, CONS_MAX
from store import Star, Action

MAG_MIN = 0
MAG_MAX = 10000
RA_MIN = 0
RA_MAX = 360000
DEC_MIN = -90000
DEC_MAX = 90000

def parse_coords(tokens, base):
    """Read mag/ra/dec from a token slice, returning None on syntax failure."""
    mag = parse_int(tokens[base])
    ra = parse_int(tokens[base + 1])
    dec = parse_int(tokens[base + 2])
    if mag is None or ra is None or dec is None:
        return None
    return (mag, ra, dec)

def coords_valid(mag, ra, dec):
    if not in_range(mag, MAG_MIN, MAG_MAX):
        return False
    if not in_range(ra, RA_MIN, RA_MAX):
        return False
    return in_range(dec, DEC_MIN, DEC_MAX)

def apply_add(store, tokens):
    if len(tokens) != 7:
        return "E_ARGS"
    sid = tokens[1]
    name = tokens[2]
    cons = tokens[6]
    if not valid_token(sid, ID_MAX) or not valid_token(name, NAME_MAX):
        return "E_ARGS"
    coords = parse_coords(tokens, 3)
    if coords is None or not valid_token(cons, CONS_MAX):
        return "E_ARGS"
    mag, ra, dec = coords
    if not coords_valid(mag, ra, dec):
        return "E_DOMAIN"
    if store.get(sid) is not None:
        return "E_DUP"
    star = Star(sid, name, mag, ra, dec, cons)
    store.put(star)
    store.journal.append(Action("ADD", star.clone(), None))
    return None

def apply_update(store, tokens):
    if len(tokens) != 6:
        return "E_ARGS"
    sid = tokens[1]
    cons = tokens[5]
    if not valid_token(sid, ID_MAX) or not valid_token(cons, CONS_MAX):
        return "E_ARGS"
    coords = parse_coords(tokens, 2)
    if coords is None:
        return "E_ARGS"
    mag, ra, dec = coords
    if not coords_valid(mag, ra, dec):
        return "E_DOMAIN"
    old = store.get(sid)
    if old is None:
        return "E_MISSING"
    snapshot = old.clone()
    old.mag = mag
    old.ra = ra
    old.dec = dec
    old.cons = cons
    store.put(old)
    store.journal.append(Action("UPDATE", old.clone(), snapshot))
    return None

def apply_delete(store, tokens):
    if len(tokens) != 2:
        return "E_ARGS"
    sid = tokens[1]
    if not valid_token(sid, ID_MAX):
        return "E_ARGS"
    old = store.get(sid)
    if old is None:
        return "E_MISSING"
    store.drop(sid)
    store.journal.append(Action("DEL", old.clone(), None))
    return None
