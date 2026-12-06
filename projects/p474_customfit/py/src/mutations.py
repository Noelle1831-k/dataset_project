"""State transitions for profiles, exercise definitions, and workout logs."""

import history
import store as storelib


def save_profile(store, spec):
    old = storelib.find_profile(store, spec["uid"])
    existed = old is not None
    history.record_profile(store, spec["uid"], existed, old)
    storelib.put_profile(
        store,
        spec["uid"],
        {
            "uid": spec["uid"],
            "level": spec["level"],
            "goal": spec["goal"],
            "minutes": spec["minutes"],
        },
    )
    return spec["uid"], None


def add_exercise(store, spec):
    if storelib.find_exercise(store, spec["eid"]) is not None:
        return None, "DUP_EXERCISE"
    history.record_add(store, spec["eid"])
    storelib.put_exercise(store, dict(spec))
    return spec["eid"], None


def log_session(store, spec):
    profile, err = storelib.require_profile(store, spec["uid"])
    if err is not None:
        return None, err
    exercise, err = storelib.require_exercise(store, spec["eid"])
    if err is not None:
        return None, err
    log = {
        "uid": profile["uid"],
        "eid": exercise["eid"],
        "day": spec["day"],
        "minutes": spec["minutes"],
    }
    history.record_log(store, log)
    storelib.append_log(store, log)
    return log, None
