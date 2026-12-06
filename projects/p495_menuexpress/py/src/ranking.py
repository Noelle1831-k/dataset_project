"""Deterministic multi-key ranking of restaurants by tag-weighted score."""

import parser
import query
import store


def score_rows(st, tag):
    rows = []
    for rest in st["rest"]:
        picked = query.dishes_with_tag(st, rest["id"], tag)
        if len(picked) == 0:
            continue
        price_sum = 0
        cal_sum = 0
        min_prep = -1
        for dish in picked:
            price_sum += dish["price"]
            cal_sum += dish["cal"]
            if min_prep < 0 or dish["prep"] < min_prep:
                min_prep = dish["prep"]
        if min_prep < 0:
            min_prep = 0
        count = len(picked)
        score = (price_sum * 100) // count + cal_sum // count - min_prep // 10
        rows.append({"rid": rest["id"], "score": score, "n": count,
                     "avg": price_sum // count})
    rows.sort(key=lambda row: (-row["score"], -row["n"], row["rid"]))
    return rows


def cmd_rank(st, hist, args):
    if len(args) != 2:
        return "ERR ARGS"
    k = parser.parse_int(args[0])
    tag = args[1]
    if k is None or k < 1 or k > 50:
        return "ERR BAD_NUM"
    if not parser.valid_tag(tag):
        return "ERR BAD_TAG"
    rows = score_rows(st, tag)
    if len(rows) == 0:
        return "ERR NO_MATCH"
    limit = k
    if limit > len(rows):
        limit = len(rows)
    out = []
    for pos in range(limit):
        row = rows[pos]
        out.append("RANK %d %s %d %d %d" % (pos + 1, row["rid"], row["score"],
                                           row["n"], row["avg"]))
    return "\n".join(out)


def top_restaurant(st):
    best = None
    for rest in st["rest"]:
        count = len(query.dishes_of_rest(st, rest["id"]))
        if count == 0:
            continue
        if best is None or count > best["n"] or (count == best["n"] and rest["id"] < best["rid"]):
            best = {"rid": rest["id"], "n": count}
    return best
