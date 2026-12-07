from parser import MAX_LIMIT, valid_id
import query
import analytics


def compare(store, trip_id, mode, limit):
    if not valid_id(trip_id):
        return None, "ID"
    trip = query.find_trip(store, trip_id)
    if trip is None:
        return None, "TRIP_NOT_FOUND"
    plans = query.visible_plans(store, mode)
    if not plans:
        return None, "NO_PLANS"
    rows = []
    for plan in plans:
        total = analytics.compute_total(plan, trip)
        rows.append({
            "id": plan["id"],
            "mode": plan["mode"],
            "total": total,
        })
    rows.sort(key=lambda row: (row["total"], row["id"]))
    if limit > MAX_LIMIT:
        limit = MAX_LIMIT
    return rows[:limit], None


def rank_all(plans, trip):
    rows = []
    for plan in plans:
        total = analytics.compute_total(plan, trip)
        rows.append({"id": plan["id"], "mode": plan["mode"], "total": total})
    rows.sort(key=lambda row: (row["total"], row["id"]))
    return rows


def ranks_with_ties(rows):
    values = []
    last_total = None
    rank = 0
    for index, row in enumerate(rows):
        if last_total is None or row["total"] != last_total:
            rank = index + 1
            last_total = row["total"]
        values.append(rank)
    return values


def best_row(rows):
    if not rows:
        return None
    best = rows[0]
    for row in rows[1:]:
        if row["total"] < best["total"]:
            best = row
        elif row["total"] == best["total"] and row["id"] < best["id"]:
            best = row
    return best
