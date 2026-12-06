"""Aggregate statistics and the forward budget planning routine."""

from parser import parse_int
from ranking import score

PLAN_EPOCH = 2026


def distinct_years(trips):
    years = []
    for trip in trips:
        years.append(trip["year"])
    years.sort()
    count = 0
    previous = None
    for year in years:
        if previous is None or year != previous:
            count += 1
            previous = year
    return count


def median_rating(trips):
    """Lower median of sorted ratings; zero for an empty ledger."""
    if not trips:
        return 0
    ratings = []
    for trip in trips:
        ratings.append(trip["rating"])
    ratings.sort()
    index = (len(ratings) - 1) // 2
    return ratings[index]


def best_trip(trips):
    if not trips:
        return None
    winner = trips[0]
    for trip in trips[1:]:
        trip_score = score(trip)
        winner_score = score(winner)
        if trip_score > winner_score:
            winner = trip
        elif trip_score == winner_score and trip["id"] < winner["id"]:
            winner = trip
    return winner


def render_stats(store):
    trips = list(store.trips.values())
    total_days = 0
    total_cost = 0
    total_rating = 0
    for trip in trips:
        total_days += trip["days"]
        total_cost += trip["cost"]
        total_rating += trip["rating"]
    count = len(trips)
    average = 0
    if count > 0:
        average = total_rating // count
    winner = best_trip(trips)
    best_id = "-"
    if winner is not None:
        best_id = winner["id"]
    return ["STATS trips={0} days={1} cost={2} avg={3} median={4} years={5} best={6}".format(
        count, total_days, total_cost, average, median_rating(trips),
        distinct_years(trips), best_id)]


def planned_trips(trips):
    planned = []
    for trip in trips:
        if trip["year"] >= PLAN_EPOCH:
            planned.append(trip)
    for i in range(1, len(planned)):
        probe = planned[i]
        j = i - 1
        while j >= 0 and cheaper(probe, planned[j]):
            planned[j + 1] = planned[j]
            j -= 1
        planned[j + 1] = probe
    return planned


def cheaper(left, right):
    if left["cost"] != right["cost"]:
        return left["cost"] < right["cost"]
    return left["id"] < right["id"]


def render_plan(store, argv):
    if len(argv) != 1:
        return ["ERR SYNTAX"]
    budget = parse_int(argv[0])
    if budget is None:
        return ["ERR SYNTAX"]
    if budget < 0 or budget > 1000000000:
        return ["ERR DOMAIN"]
    used = 0
    chosen = []
    for trip in planned_trips(list(store.trips.values())):
        if used + trip["cost"] <= budget:
            chosen.append(trip["id"])
            used += trip["cost"]
    ids = "-"
    if chosen:
        ids = ",".join(chosen)
    return ["PLAN count={0} cost={1} ids={2}".format(len(chosen), used, ids)]
