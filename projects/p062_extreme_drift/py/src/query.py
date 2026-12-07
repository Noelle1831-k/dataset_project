import store


def car_summary(session, car_id):
    count = 0
    best = 0
    for run in session["runs"]:
        if run["car_id"] != car_id:
            continue
        count += 1
        if count == 1 or run["score"] > best:
            best = run["score"]
    return best, count


def collect(session, min_score):
    rows = []
    for car_id in session["cars"]:
        best, count = car_summary(session, car_id)
        if count == 0:
            continue
        if best < min_score:
            continue
        rows.append({"id": car_id, "best": best, "count": count})
    return rows


def leader(session):
    chosen = None
    best_score = 0
    for car_id in session["cars"]:
        best, count = car_summary(session, car_id)
        if count == 0:
            continue
        if chosen is None or best > best_score or (best == best_score and car_id < chosen):
            chosen = car_id
            best_score = best
    return chosen, best_score
