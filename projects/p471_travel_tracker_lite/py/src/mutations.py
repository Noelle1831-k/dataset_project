"""State transitions: create, update and delete trips with full validation.

Each mutation validates the raw argument strings in a fixed order and only
touches the store after a snapshot has been recorded.
"""

from parser import valid_token, parse_bounded, parse_activity_list
from parser import ID_MAX, DEST_MAX
from store import MAX_DAY, MAX_BUDGET, MAX_SCORE, MAX_TRIPS
from store import find_index, count_of, add_trip, remove_at, get_trip
from history import hist_push


def validate_pair(s_budget, s_score):
    """Shared numeric guard for the additive and update paths."""
    budget = parse_bounded(s_budget, 0, MAX_BUDGET)
    if budget is None:
        return None, "BUDGET"
    score = parse_bounded(s_score, 0, MAX_SCORE)
    if score is None:
        return None, "SCORE"
    return (budget, score), None


def mut_add(store, tid, dest, s_start, s_end, s_budget, s_score, s_acts):
    """Append a brand new trip; returns an error code or None."""
    if not valid_token(tid, ID_MAX):
        return "ID"
    if not valid_token(dest, DEST_MAX):
        return "DEST"
    start = parse_bounded(s_start, 0, MAX_DAY)
    end = parse_bounded(s_end, 0, MAX_DAY)
    if start is None or end is None:
        return "RANGE"
    if start > end:
        return "RANGE"
    pair, err = validate_pair(s_budget, s_score)
    if err is not None:
        return err
    budget, score = pair
    acts = parse_activity_list(s_acts)
    if acts is None:
        return "ACT"
    if find_index(store, tid) >= 0:
        return "EXISTS"
    if count_of(store) >= MAX_TRIPS:
        return "CAPACITY"
    hist_push(store, "ADD " + tid)
    add_trip(store, {
        "id": tid,
        "dest": dest,
        "start": start,
        "end": end,
        "budget": budget,
        "score": score,
        "acts": acts,
    })
    return None


def mut_upd(store, tid, s_budget, s_score):
    """Rewrite the money/quality pair of an existing trip."""
    if not valid_token(tid, ID_MAX):
        return "ID"
    pair, err = validate_pair(s_budget, s_score)
    if err is not None:
        return err
    budget, score = pair
    trip = get_trip(store, tid)
    if trip is None:
        return "MISSING"
    hist_push(store, "UPD " + tid)
    trip["budget"] = budget
    trip["score"] = score
    return None


def mut_del(store, tid):
    """Drop a trip from the container, remembering the pre-state."""
    if not valid_token(tid, ID_MAX):
        return "ID"
    idx = find_index(store, tid)
    if idx < 0:
        return "MISSING"
    hist_push(store, "DEL " + tid)
    remove_at(store, idx)
    return None
