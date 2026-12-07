"""Deterministic department ranking with multi-key tie-breaking."""

from store import DEPTS


def dept_score(level, invested):
    bonus = invested // 1000
    if bonus > 99999:
        bonus = 99999
    return level * 100000 + bonus


def rank_rows(state):
    rows = []
    for name in DEPTS:
        level = state["levels"][name]
        invested = state["dept_invest"][name]
        score = dept_score(level, invested)
        rows.append({"name": name, "level": level, "invested": invested, "score": score})
    rows.sort(key=lambda row: (-row["level"], -row["invested"], row["name"]))
    return rows


def rank_lines(state):
    rows = rank_rows(state)
    lines = []
    position = 1
    for row in rows:
        lines.append("RANK " + str(position) + " " + row["name"] + " " + str(row["level"]) + " " + str(row["invested"]) + " " + str(row["score"]))
        position += 1
    return lines
