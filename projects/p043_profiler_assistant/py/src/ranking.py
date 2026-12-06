"""Deterministic multi-key ranking with ascending-id tie breaks."""

import parser
import store

METRICS = ("self", "cpu", "mem", "io", "inclusive")


def rank_rows(session, metric, limit):
    rows = []
    for fid in store.frame_ids(session):
        frame = session["frames"][fid]
        value = store.metric_value(session, frame, metric)
        if value is None:
            return None
        rows.append((value, fid))
    rows.sort(key=lambda pair: (-pair[0], pair[1]))
    if limit < len(rows):
        rows = rows[:limit]
    else:
        rows = rows[:]
    return rows


def cmd_rank(sessions, tokens):
    if len(tokens) != 4:
        return ["ERR ARGS"]
    sid = parser.parse_ident(tokens[1])
    limit = parser.parse_int(tokens[2], 1, 1000)
    metric = tokens[3]
    if sid is None or limit is None:
        return ["ERR ARGS"]
    if metric not in METRICS:
        return ["ERR METRIC"]
    session = sessions.get(sid)
    if session is None:
        return ["ERR NO_SESSION"]
    rows = rank_rows(session, metric, limit)
    if rows is None:
        return ["ERR METRIC"]
    lines = ["RANK %s" % metric]
    pos = 0
    while pos < len(rows):
        value, fid = rows[pos]
        lines.append("R %d %d %d" % (pos + 1, fid, value))
        pos += 1
    return lines
