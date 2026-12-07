"""State transitions for setups, drifts and run archiving."""

import store


def evaluate_drift(car, track, corner, session, angle, speed, ticks):
    grip_bp = session["grip_bp"]
    power_bp = session["power_bp"]
    weight_bp = session["weight_bp"]
    effective_grip = car["grip"] * grip_bp // 10000 + track["bonus"]
    grip_scale = 200 + effective_grip // 4
    eff_power = car["power"] * power_bp // 10000
    eff_weight = car["mass"] * weight_bp // 10000
    style_bp = 10000 + (eff_power * 10000) // (eff_weight + 200)
    angle_delta = abs(angle - corner[0])
    ideal_speed = 60 + corner[1] * 12
    speed_delta = abs(speed - ideal_speed)
    if angle_delta <= 4:
        line_bonus = 250
    elif angle_delta <= 10:
        line_bonus = 120
    else:
        line_bonus = 20
    combo = session["combo"] + 1 if line_bonus >= 120 else 0
    capped = combo if combo < 10 else 10
    raw = (angle * speed) // 10
    unit = raw * grip_scale // 100
    zoom = unit * style_bp // 10000
    per_tick = zoom * ticks
    combo_bp = 10000 + capped * 250
    gain = per_tick * combo_bp // 10000
    if speed_delta > 20:
        gain -= (speed_delta - 20) * ticks * 3
    if gain < 0:
        gain = 0
    cost = ticks * (1 + speed // 100) + eff_weight // 400
    return gain, combo, cost


def apply_drift(session, car, track, angle, speed, ticks):
    if angle < 15 or angle > 75:
        return "ANGLE_RANGE", None
    if speed < 40 or speed > 220:
        return "SPEED_RANGE", None
    if ticks < 1 or ticks > 20:
        return "TICKS_RANGE", None
    corner = store.corner_of(track, session["corner_index"])
    gain, combo, cost = evaluate_drift(car, track, corner, session, angle, speed, ticks)
    if cost > session["fuel"]:
        return "NO_FUEL", None
    store.push_history(session, store.snapshot(session, "drift"))
    session["score"] += gain
    session["fuel"] -= cost
    session["combo"] = combo
    if combo > session["max_combo"]:
        session["max_combo"] = combo
    session["drifts"] += 1
    session["corner_index"] = (session["corner_index"] + 1) % len(track["corners"])
    info = {"gain": gain, "combo": combo, "cost": cost}
    return None, info


def apply_setup(session, grip_bp, power_bp, weight_bp):
    for value in (grip_bp, power_bp, weight_bp):
        if value < 5000 or value > 15000:
            return "BP_RANGE", None
    store.push_history(session, store.snapshot(session, "setup"))
    session["grip_bp"] = grip_bp
    session["power_bp"] = power_bp
    session["weight_bp"] = weight_bp
    info = {"grip": grip_bp, "power": power_bp, "weight": weight_bp}
    return None, info


def finish_run(session, garage, car, track):
    if session["drifts"] < 1:
        return "EMPTY_RUN", None
    run = {
        "car": car["id"],
        "track": track["id"],
        "score": session["score"],
        "drifts": session["drifts"],
        "max_combo": session["max_combo"],
    }
    entry = garage.archive(run)
    if entry is None:
        return "RUN_LIMIT", None
    return None, entry
