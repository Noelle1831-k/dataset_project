"""Filtering and id-ordered listing over the car registry."""


def list_cars(state, min_speed):
    picked = []
    for car in state["cars"]:
        if car["speed"] < min_speed:
            continue
        picked.append(car)
    picked.sort(key=lambda item: item["id"])
    return picked


def cars_on_track(state, track):
    seen = []
    for res in state["results"]:
        if res["track"] != track:
            continue
        if res["car"] in seen:
            continue
        seen.append(res["car"])
    return seen


def fastest_for(state, track, cid):
    best = None
    for res in state["results"]:
        if res["track"] != track or res["car"] != cid:
            continue
        if best is None or res["ms"] < best["ms"]:
            best = res
    return best
