"""Deterministic multi-key series ranking."""
import parser


def series_metrics(state):
    rows = []
    for series_id, series in state["series"].items():
        unacked = 0
        total = 0
        score = 0
        for anomaly in state["anomalies"]:
            if anomaly["sid"] != series_id:
                continue
            total += 1
            score += anomaly["score"]
            if not anomaly["acked"]:
                unacked += 1
        rows.append((series_id, unacked, total, score))
    return rows


def rank_key(row):
    return (-row[1], -row[2], -row[3], row[0])


def rank_series(state, parts):
    if len(parts) != 2:
        return "ERR SYNTAX"
    limit = parser.parse_int(parts[1])
    if limit is None:
        return "ERR ARG"
    if limit < 1 or limit > 100:
        return "ERR RANGE"
    rows = series_metrics(state)
    if not rows:
        return "OK RANK none"
    rows.sort(key=rank_key)
    lines = []
    for row in rows[:limit]:
        lines.append("RANK {} {} {} {}".format(row[0], row[1], row[2], row[3]))
    return "\n".join(lines)
