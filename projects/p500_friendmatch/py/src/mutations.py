"""State transitions for ADD, UPDATE and DELETE with rollback recording."""
from parser import normalize_city, parse_id, parse_int, parse_interests, parse_word
from store import MAX_PROFILES


def add_profile(store, history, args):
    if len(args) != 5:
        return "ERR ARG"
    profile_id = parse_id(args[0])
    name = parse_word(args[1])
    age = parse_int(args[2])
    city = normalize_city(args[3])
    interests = parse_interests(args[4])
    if profile_id is None:
        return "ERR ID"
    if name is None:
        return "ERR NAME"
    if age is None or age < 18 or age > 99:
        return "ERR AGE"
    if city is None:
        return "ERR CITY"
    if interests is None:
        return "ERR INTERESTS"
    if store.exists(profile_id):
        return "ERR EXISTS"
    if store.count() >= MAX_PROFILES:
        return "ERR CAPACITY"
    history.record("ADD " + profile_id, store.snapshot())
    store.put({
        "id": profile_id,
        "name": name,
        "age": age,
        "city": city,
        "interests": interests,
    })
    return "OK ADD " + profile_id


def update_profile(store, history, args):
    if len(args) != 3:
        return "ERR ARG"
    profile_id = parse_id(args[0])
    field = args[1].lower()
    if profile_id is None:
        return "ERR ID"
    if field not in ("name", "age", "city", "interests"):
        return "ERR FIELD"
    profile = store.get(profile_id)
    if profile is None:
        return "ERR NO_USER"
    if field == "name":
        value = parse_word(args[2])
        if value is None:
            return "ERR NAME"
    elif field == "city":
        value = normalize_city(args[2])
        if value is None:
            return "ERR CITY"
    elif field == "age":
        value = parse_int(args[2])
        if value is None or value < 18 or value > 99:
            return "ERR AGE"
    else:
        value = parse_interests(args[2])
        if value is None:
            return "ERR INTERESTS"
    history.record("UPDATE " + profile_id + " " + field, store.snapshot())
    profile[field] = value
    return "OK UPDATE " + profile_id


def delete_profile(store, history, args):
    if len(args) != 1:
        return "ERR ARG"
    profile_id = parse_id(args[0])
    if profile_id is None:
        return "ERR ID"
    if not store.exists(profile_id):
        return "ERR NO_USER"
    history.record("DELETE " + profile_id, store.snapshot())
    store.remove(profile_id)
    return "OK DELETE " + profile_id
