"""State transitions for sites, trips and planned visits."""

from store import MAX_SITES, MAX_TRIPS, MAX_VISITS
from parser import parse_int, valid_id, valid_country, valid_kind


def cmd_add_site(state, parts):
    if len(parts) != 7:
        return "ERR SYNTAX"
    site_id = parts[1]
    country = parts[2]
    kind = parts[3]
    if not valid_id(site_id):
        return "ERR ARG"
    if not valid_country(country):
        return "ERR ARG"
    if not valid_kind(kind):
        return "ERR KIND"
    rating = parse_int(parts[4], 0, 10000)
    fee = parse_int(parts[5], 0, 1000000)
    duration = parse_int(parts[6], 1, 100000)
    if rating is None or fee is None or duration is None:
        return "ERR RANGE"
    if state.site(site_id) is not None:
        return "ERR DUP_ID"
    if len(state.sites) >= MAX_SITES:
        return "ERR LIMIT"
    record = {
        "id": site_id,
        "country": country,
        "kind": kind,
        "rating": rating,
        "fee": fee,
        "duration": duration,
    }
    state.add_site(record)
    state.record({"action": "ADD_SITE", "site": site_id})
    return "OK SITE " + site_id


def cmd_add_trip(state, parts):
    if len(parts) != 6:
        return "ERR SYNTAX"
    trip_id = parts[1]
    country = parts[2]
    if not valid_id(trip_id):
        return "ERR ARG"
    if not valid_country(country):
        return "ERR ARG"
    start_day = parse_int(parts[3], 0, 36500)
    days = parse_int(parts[4], 1, 60)
    budget = parse_int(parts[5], 0, 100000000)
    if start_day is None or days is None or budget is None:
        return "ERR RANGE"
    if state.trip(trip_id) is not None:
        return "ERR DUP_ID"
    if len(state.trips) >= MAX_TRIPS:
        return "ERR LIMIT"
    record = {
        "id": trip_id,
        "country": country,
        "start": start_day,
        "days": days,
        "budget": budget,
        "visits": [],
    }
    state.add_trip(record)
    state.record({"action": "ADD_TRIP", "trip": trip_id})
    return "OK TRIP " + trip_id


def cmd_plan(state, parts):
    if len(parts) != 4:
        return "ERR SYNTAX"
    trip = state.trip(parts[1])
    if trip is None:
        return "ERR NO_TRIP"
    site = state.site(parts[2])
    if site is None:
        return "ERR NO_SITE"
    day = parse_int(parts[3], 0, 59)
    if day is None:
        return "ERR RANGE"
    if site["country"] != trip["country"]:
        return "ERR COUNTRY"
    if day >= trip["days"]:
        return "ERR DAY"
    if state.find_visit(trip, site["id"]) is not None:
        return "ERR DUP_VISIT"
    if len(trip["visits"]) >= MAX_VISITS:
        return "ERR LIMIT"
    load = state.day_load(trip, day)
    if load + site["duration"] > 480:
        return "ERR FULL"
    spent = state.spent(trip)
    if spent + site["fee"] > trip["budget"]:
        return "ERR BUDGET"
    trip["visits"].append({"site": site["id"], "day": day})
    state.record({"action": "PLAN", "trip": trip["id"], "site": site["id"], "day": day})
    return "OK %d %d" % (len(trip["visits"]), state.spent(trip))


def cmd_unplan(state, parts):
    if len(parts) != 3:
        return "ERR SYNTAX"
    trip = state.trip(parts[1])
    if trip is None:
        return "ERR NO_TRIP"
    visit = state.find_visit(trip, parts[2])
    if visit is None:
        return "ERR NO_VISIT"
    trip["visits"].remove(visit)
    state.record({"action": "UNPLAN", "trip": trip["id"], "site": visit["site"], "day": visit["day"]})
    return "OK %d %d" % (len(trip["visits"]), state.spent(trip))


def cmd_rate(state, parts):
    if len(parts) != 3:
        return "ERR SYNTAX"
    site = state.site(parts[1])
    if site is None:
        return "ERR NO_SITE"
    rating = parse_int(parts[2], 0, 10000)
    if rating is None:
        return "ERR RANGE"
    state.record({"action": "RATE", "site": site["id"], "old": site["rating"]})
    site["rating"] = rating
    return "OK %d" % rating
