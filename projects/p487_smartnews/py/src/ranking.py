"""Weighted scoring, deterministic comparator and top-K selection."""

import store as st

QUALITY_WEIGHT = 5
FRESH_WEIGHT = 3
PREF_WEIGHT = 4
SCORE_DIVISOR = 12


def score_of(article, pref_bp):
    base = article["quality"] * QUALITY_WEIGHT
    base += article["freshness"] * FRESH_WEIGHT
    base += pref_bp * PREF_WEIGHT
    return base // SCORE_DIVISOR


def better(left, right):
    if left["score"] != right["score"]:
        return left["score"] > right["score"]
    if left["article"]["quality"] != right["article"]["quality"]:
        return left["article"]["quality"] > right["article"]["quality"]
    if left["article"]["freshness"] != right["article"]["freshness"]:
        return left["article"]["freshness"] > right["article"]["freshness"]
    return left["article"]["id"] < right["article"]["id"]


def insert_ranked(chosen, candidate, limit):
    pos = 0
    while pos < len(chosen):
        if better(candidate, chosen[pos]):
            break
        pos += 1
    if pos >= limit:
        return
    chosen.insert(pos, candidate)
    if len(chosen) > limit:
        chosen.pop()


def recommend(catalog, user, limit):
    chosen = []
    for key in catalog["articles"]:
        article = catalog["articles"][key]
        pref_bp = st.pref_weight(catalog, user, article["topic"])
        candidate = {"article": article, "score": score_of(article, pref_bp)}
        insert_ranked(chosen, candidate, limit)
    if len(chosen) == 0:
        return "REC NONE"
    parts = []
    for item in chosen:
        parts.append("%s:%d" % (item["article"]["id"], item["score"]))
    return "REC " + " ".join(parts)
