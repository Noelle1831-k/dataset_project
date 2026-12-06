import query


def rank_rows(st):
    rows = []
    for mid in st.ids():
        m = st.get(mid)
        rows.append({
            "id": mid,
            "lines": m["lines"],
            "impact": len(query.impact(st, mid)),
        })
    rows.sort(key=lambda r: (-r["impact"], -r["lines"], r["id"]))
    return rows


def top(st, k):
    rows = rank_rows(st)
    if k < len(rows):
        rows = rows[:k]
    return rows


def format_top(rows):
    out = ["TOP " + str(len(rows))]
    rank = 1
    for r in rows:
        out.append(str(rank) + " " + r["id"] + " " + str(r["impact"]) + " " + str(r["lines"]))
        rank += 1
    return out
