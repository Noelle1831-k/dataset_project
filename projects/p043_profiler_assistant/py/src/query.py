"""Range scans, predicate matching and deterministic frame listings."""

import parser
import store

SELF_HI = 100000


def select_by_self(session, lo, hi):
    rows = []
    for fid in store.frame_ids(session):
        frame = session["frames"][fid]
        value = frame["self_ms"]
        if value < lo:
            continue
        if value > hi:
            continue
        rows.append(frame)
    rows.sort(key=lambda frame: (-frame["self_ms"], frame["fid"]))
    return rows


def format_frame(frame):
    return "F %d %d %s %d %d %d %d" % (
        frame["fid"],
        frame["pid"],
        frame["name"],
        frame["self_ms"],
        frame["cpu_ms"],
        frame["mem_kb"],
        frame["io_ops"],
    )


def cmd_list(sessions, tokens):
    if len(tokens) != 4:
        return ["ERR ARGS"]
    sid = parser.parse_ident(tokens[1])
    bounds = parser.bounded_pair(tokens[2], tokens[3], 0, SELF_HI)
    if sid is None or bounds is None:
        return ["ERR ARGS"]
    session = sessions.get(sid)
    if session is None:
        return ["ERR NO_SESSION"]
    rows = select_by_self(session, bounds[0], bounds[1])
    lines = ["LIST %d" % len(rows)]
    for frame in rows:
        lines.append(format_frame(frame))
    return lines
