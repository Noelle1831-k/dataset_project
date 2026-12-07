"""Filtering, inclusive duration range scans and row formatting."""

try:
    from . import parser
except ImportError:
    import parser
try:
    from . import ranking
except ImportError:
    import ranking

NO_FILTER_LO = 10
NO_FILTER_HI = 60000


def select(store, lo_tok, hi_tok):
    """Return (error_code_or_None, [(position, note), ...]) for the scan."""
    lo = NO_FILTER_LO
    hi = NO_FILTER_HI
    if lo_tok is not None:
        lo = parser.parse_int(lo_tok)
        hi = parser.parse_int(hi_tok)
        if lo is None or hi is None:
            return ("SYNTAX", [])
        if lo > hi or hi < NO_FILTER_LO or lo > NO_FILTER_HI:
            return ("RANGE", [])
    rows = []
    for pos, ev in enumerate(store.events):
        if ev.dur < lo or ev.dur > hi:
            continue
        rows.append((pos, ev))
    return (None, rows)


def render(store, rows):
    """Build the CNT header plus one ROW line per selected event."""
    lines = ["CNT %d" % len(rows)]
    for pos, ev in rows:
        lines.append(
            "ROW %d %s %d %d %d %d"
            % (pos, ev.id, ev.pitch, ev.dur, ev.vel, ranking.score(store, ev))
        )
    return "\n".join(lines)
