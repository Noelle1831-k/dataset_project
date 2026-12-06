"""AstroViewer CLI: stdin line protocol router and execution loop."""

import sys

from analytics import stats_line
from history import History
from mutations import add_object, build_object, configure_observer, delete_object, update_object
from parser import MAX_ID, in_range, is_lower_word, lower, parse_int, parse_kind, tokenize
from query import search, visible
from ranking import rank
from store import Catalog, Observer

VISIBLE_ALT_MIN = -90000
VISIBLE_ALT_MAX = 90000
MAG_CAP_MIN = -30000
MAG_CAP_MAX = 30000
RANK_MAX = 512


def render(prefix, ids):
    """Join an id list onto a result line without trailing spaces."""
    if not ids:
        return "%s 0" % prefix
    parts = [prefix, str(len(ids))]
    for oid in ids:
        parts.append(str(oid))
    return " ".join(parts)


def word_ok(tok):
    """Names and constellations are short lowercase alphanumeric tokens."""
    if tok is None:
        return False
    return is_lower_word(lower(tok), 32)


def cmd_loc(tokens, state):
    if len(tokens) != 4:
        return "ERR SYNTAX"
    lat, ok1 = parse_int(tokens[1])
    lon, ok2 = parse_int(tokens[2])
    utc, ok3 = parse_int(tokens[3])
    if not (ok1 and ok2 and ok3):
        return "ERR ARG"
    err = configure_observer(state["observer"], lat, lon, utc)
    if err is not None:
        return "ERR " + err
    return "OK LOC %d" % state["observer"].lst_mdeg()


def cmd_add(tokens, state):
    if len(tokens) != 8:
        return "ERR SYNTAX"
    oid, ok1 = parse_int(tokens[1])
    ra, ok2 = parse_int(tokens[4])
    dec, ok3 = parse_int(tokens[5])
    mag, ok4 = parse_int(tokens[6])
    if not (ok1 and ok2 and ok3 and ok4):
        return "ERR ARG"
    kind = parse_kind(tokens[3])
    if kind is None or not word_ok(tokens[2]) or not word_ok(tokens[7]):
        return "ERR ARG"
    if not in_range(oid, 1, MAX_ID):
        return "ERR RANGE"
    obj = build_object(oid, tokens[2], kind, ra, dec, mag, tokens[7])
    if not in_range(ra, 0, 359999) or not in_range(dec, -90000, 90000):
        return "ERR RANGE"
    if not in_range(mag, MAG_CAP_MIN, MAG_CAP_MAX):
        return "ERR RANGE"
    err = add_object(state["catalog"], state["history"], obj)
    if err is not None:
        return "ERR " + err
    return "OK ADD %d" % oid


def cmd_del(tokens, state):
    if len(tokens) != 2:
        return "ERR SYNTAX"
    oid, ok = parse_int(tokens[1])
    if not ok:
        return "ERR ARG"
    err = delete_object(state["catalog"], state["history"], oid)
    if err is not None:
        return "ERR " + err
    return "OK DEL %d" % oid


def cmd_upd(tokens, state):
    if len(tokens) != 4:
        return "ERR SYNTAX"
    oid, ok = parse_int(tokens[1])
    if not ok:
        return "ERR ARG"
    field = lower(tokens[2])
    value_text = tokens[3]
    value_int = None
    if field in ("ra", "dec", "mag"):
        value_int, num_ok = parse_int(value_text)
        if not num_ok:
            return "ERR ARG"
    elif field in ("name", "const"):
        if not word_ok(value_text):
            return "ERR ARG"
        value_text = lower(value_text)
    elif field == "kind":
        value_text = parse_kind(value_text)
        if value_text is None:
            return "ERR ARG"
    else:
        return "ERR ARG"
    err = update_object(state["catalog"], state["history"], oid, field, value_text, value_int)
    if err is not None:
        return "ERR " + err
    return "OK UPD %d" % oid


def cmd_search(tokens, state):
    if len(tokens) != 2:
        return "ERR SYNTAX"
    if not word_ok(tokens[1]):
        return "ERR ARG"
    hits = search(state["catalog"], tokens[1])
    return render("RESULT", hits)


def cmd_visible(tokens, state):
    if len(tokens) != 3:
        return "ERR SYNTAX"
    min_alt, ok1 = parse_int(tokens[1])
    max_mag, ok2 = parse_int(tokens[2])
    if not (ok1 and ok2):
        return "ERR ARG"
    if not in_range(min_alt, VISIBLE_ALT_MIN, VISIBLE_ALT_MAX):
        return "ERR RANGE"
    if not in_range(max_mag, MAG_CAP_MIN, MAG_CAP_MAX):
        return "ERR RANGE"
    rows = visible(state["catalog"], state["observer"], min_alt, max_mag)
    ids = []
    for pair in rows:
        ids.append(pair[0])
    return render("VISIBLE", ids)


def cmd_rank(tokens, state):
    if len(tokens) != 2:
        return "ERR SYNTAX"
    k, ok = parse_int(tokens[1])
    if not ok:
        return "ERR ARG"
    if not in_range(k, 0, RANK_MAX):
        return "ERR RANGE"
    return render("RANK", rank(state["catalog"], k))


def cmd_stats(tokens, state):
    if len(tokens) != 1:
        return "ERR SYNTAX"
    return stats_line(state["catalog"])


def cmd_undo(tokens, state):
    if len(tokens) != 1:
        return "ERR SYNTAX"
    applied = state["history"].undo(state["catalog"])
    if not applied:
        return "ERR NO_UNDO"
    return "OK UNDO"


ROUTES = {
    "LOC": cmd_loc,
    "ADD": cmd_add,
    "DEL": cmd_del,
    "UPD": cmd_upd,
    "SEARCH": cmd_search,
    "VISIBLE": cmd_visible,
    "RANK": cmd_rank,
    "STATS": cmd_stats,
    "UNDO": cmd_undo,
}


def dispatch(line, state):
    """Execute one input line, returning the response or None for no-ops."""
    tokens = tokenize(line)
    if not tokens:
        return None
    cmd = tokens[0].upper()
    if cmd == "QUIT":
        return "QUIT"
    handler = ROUTES.get(cmd)
    if handler is None:
        return "ERR UNKNOWN"
    return handler(tokens, state)


def main():
    state = {"catalog": Catalog(), "observer": Observer(), "history": History()}
    lines = sys.stdin.read().split("\n")
    for line in lines:
        if line.strip() == "":
            continue
        out = dispatch(line, state)
        if out is None:
            continue
        if out == "QUIT":
            break
        print(out)
    return 0


if __name__ == "__main__":
    sys.exit(main())
