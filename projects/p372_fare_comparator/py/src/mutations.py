from parser import MAX_HISTORY, parse_int, valid_id, normalize_mode


def make_plan(tokens, start):
    base = parse_int(tokens[start], 0, 100000)
    per_km = parse_int(tokens[start + 1], 0, 100000)
    per_min = parse_int(tokens[start + 2], 0, 100000)
    discount = parse_int(tokens[start + 3], 0, 9000)
    if base is None or per_km is None or per_min is None or discount is None:
        return None, "RANGE"
    return {
        "base": base,
        "per_km": per_km,
        "per_min": per_min,
        "discount": discount,
    }, None


def parse_add(tokens):
    if len(tokens) != 7:
        return None, "ARGS"
    plan_id = tokens[1]
    if not valid_id(plan_id):
        return None, "ID"
    mode = normalize_mode(tokens[2])
    if mode is None or mode == "ALL":
        return None, "MODE"
    values, error = make_plan(tokens, 3)
    if error is not None:
        return None, error
    plan = {"id": plan_id, "mode": mode}
    plan.update(values)
    return plan, None


def parse_update(tokens):
    if len(tokens) != 6:
        return None, "ARGS"
    plan_id = tokens[1]
    if not valid_id(plan_id):
        return None, "ID"
    values, error = make_plan(tokens, 2)
    if error is not None:
        return None, error
    return {"id": plan_id, "values": values}, None


def parse_trip(tokens):
    if len(tokens) != 5:
        return None, "ARGS"
    trip_id = tokens[1]
    if not valid_id(trip_id):
        return None, "ID"
    distance = parse_int(tokens[2], 0, 10000000)
    duration = parse_int(tokens[3], 0, 86400)
    passengers = parse_int(tokens[4], 1, 8)
    if distance is None or duration is None or passengers is None:
        return None, "RANGE"
    return {
        "id": trip_id,
        "distance": distance,
        "duration": duration,
        "passengers": passengers,
    }, None


def add_plan(store, history, tokens):
    plan, error = parse_add(tokens)
    if error is not None:
        return error
    if store.has_plan(plan["id"]):
        return "DUPLICATE"
    error = store.put_plan(plan)
    if error is not None:
        return error
    history.record("ADD", plan["id"])
    return None


def update_plan(store, history, tokens):
    parsed, error = parse_update(tokens)
    if error is not None:
        return error
    current = store.get_plan(parsed["id"])
    if current is None:
        return "NOT_FOUND"
    replacement = dict(current)
    replacement.update(parsed["values"])
    error = store.put_plan(replacement)
    if error is not None:
        return error
    history.record("UPDATE", parsed["id"], current)
    return None


def delete_plan(store, history, tokens):
    if len(tokens) != 2:
        return "ARGS"
    plan_id = tokens[1]
    if not valid_id(plan_id):
        return "ID"
    current = store.get_plan(plan_id)
    if current is None:
        return "NOT_FOUND"
    history.record("DEL", plan_id, current)
    store.remove_plan(plan_id)
    return None


def add_trip(store, history, tokens):
    trip, error = parse_trip(tokens)
    if error is not None:
        return error
    if store.get_trip(trip["id"]) is not None:
        return "DUPLICATE"
    error = store.add_trip(trip)
    if error is not None:
        return error
    history.record("TRIP", trip["id"])
    return None
