"""State transitions for add, update and delete commands."""

from parser import is_word, is_medium, parse_int, valid_year, valid_score


def add(store, history, argv):
    if len(argv) != 5:
        return ["ERR ARGC"]
    wid, medium, culture, year_tok, score_tok = argv
    if not is_word(wid, 24):
        return ["ERR ID"]
    if not is_medium(medium):
        return ["ERR MEDIUM"]
    if not is_word(culture, 32):
        return ["ERR CULTURE"]
    ok, year = parse_int(year_tok)
    if not ok or not valid_year(year):
        return ["ERR YEAR"]
    ok, score = parse_int(score_tok)
    if not ok or not valid_score(score):
        return ["ERR SCORE"]
    if store.has(wid):
        return ["ERR DUP_ID"]
    rec = {"id": wid, "medium": medium, "culture": culture, "year": year, "score": score}
    store.put(rec)
    history.record({"op": "ADD", "id": wid})
    return ["OK ADD %s %d" % (wid, store.size())]


def update(store, history, argv):
    if len(argv) != 2:
        return ["ERR ARGC"]
    wid, score_tok = argv
    if not is_word(wid, 24):
        return ["ERR ID"]
    ok, score = parse_int(score_tok)
    if not ok or not valid_score(score):
        return ["ERR SCORE"]
    rec = store.get(wid)
    if rec is None:
        return ["ERR NO_ID"]
    old = rec["score"]
    rec["score"] = score
    history.record({"op": "UPDATE", "id": wid, "old": old})
    return ["OK UPDATE %s %d %d" % (wid, old, score)]


def delete(store, history, argv):
    if len(argv) != 1:
        return ["ERR ARGC"]
    wid = argv[0]
    if not is_word(wid, 24):
        return ["ERR ID"]
    rec = store.get(wid)
    if rec is None:
        return ["ERR NO_ID"]
    score = rec["score"]
    store.remove(wid)
    history.record({"op": "DEL", "id": wid, "rec": rec})
    return ["OK DEL %s %d" % (wid, score)]
