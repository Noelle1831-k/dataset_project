import query


def compare_rows(left, right):
    if left["best"] != right["best"]:
        if left["best"] > right["best"]:
            return -1
        return 1
    if left["id"] < right["id"]:
        return -1
    if left["id"] > right["id"]:
        return 1
    return 0


def rank(session, min_score):
    rows = query.collect(session, min_score)
    ordered = []
    for row in rows:
        position = 0
        while position < len(ordered) and compare_rows(ordered[position], row) < 0:
            position += 1
        ordered.insert(position, row)
    return ordered


def top_lines(session, limit, min_score):
    rows = rank(session, min_score)
    visible = rows[:limit]
    lines = ["TOP " + str(len(visible))]
    for row in visible:
        lines.append(row["id"] + " " + str(row["best"]) + " " + str(row["count"]))
    return lines
