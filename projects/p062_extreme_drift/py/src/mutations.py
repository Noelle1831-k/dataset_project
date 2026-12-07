import store
import history


def score_angles(car, angles, track_grip, difficulty):
    total = 0
    combo = 0
    previous_direction = 0
    for angle in angles:
        if angle < 0:
            magnitude = -angle
            direction = -1
        else:
            magnitude = angle
            direction = 1
        base = magnitude * 120
        control = car["grip"] * 2 + car["power"] // 2
        weight_cost = car["weight"] * magnitude // 800
        boost = track_grip * magnitude // 1000 + difficulty * magnitude * 2
        corner = base + control + boost - weight_cost
        if magnitude > car["grip"]:
            corner = corner * 3 // 4
        else:
            corner = corner + 40
        if direction == previous_direction:
            combo += 1
            if combo > 4:
                combo = 4
        else:
            combo = 1
        corner = corner * combo
        if magnitude >= 120:
            corner += 300
        elif magnitude >= 70:
            corner += 150
        else:
            corner += 50
        total += corner
        previous_direction = direction
    if len(angles) >= 3:
        total += 250 * len(angles)
    return total


def add(session, car_id, power, grip, weight):
    if car_id in session["cars"]:
        return "ERR DUP_CAR"
    if len(session["cars"]) >= store.MAX_CARS:
        return "ERR LIMIT"
    store.put_car(session, {"id": car_id, "power": power, "grip": grip, "weight": weight})
    history.record(session, {"type": "ADD", "id": car_id})
    return "OK ADD " + car_id


def tune(session, car_id, power, grip, weight):
    car = store.get_car(session, car_id)
    if car is None:
        return "ERR NO_CAR"
    old = {"id": car_id, "power": car["power"], "grip": car["grip"], "weight": car["weight"]}
    car["power"] = power
    car["grip"] = grip
    car["weight"] = weight
    history.record(session, {"type": "TUNE", "id": car_id, "old": old})
    return "OK TUNE " + car_id


def delete(session, car_id):
    car, runs = store.remove_car(session, car_id)
    if car is None:
        return "ERR NO_CAR"
    history.record(session, {"type": "DEL", "id": car_id, "car": car, "runs": runs})
    return "OK DEL " + car_id


def run_drift(session, run_id, car_id, angles):
    if store.find_run(session, run_id) is not None:
        return "ERR DUP_RUN"
    car = store.get_car(session, car_id)
    if car is None:
        return "ERR NO_CAR"
    score = score_angles(car, angles, session["track_grip"], session["difficulty"])
    run = {"run_id": run_id, "car_id": car_id, "score": score}
    if not store.add_run(session, run):
        return "ERR LIMIT"
    history.record(session, {"type": "RUN", "run_id": run_id})
    return "OK RUN " + run_id + " " + str(score)
