MAX_CARS = 64
MAX_RUNS = 512


def new_session(track_grip, difficulty):
    return {
        "track_grip": track_grip,
        "difficulty": difficulty,
        "initialized": True,
        "cars": {},
        "runs": [],
        "history": [],
    }


def get_car(session, car_id):
    return session["cars"].get(car_id)


def put_car(session, car):
    session["cars"][car["id"]] = {
        "id": car["id"],
        "power": car["power"],
        "grip": car["grip"],
        "weight": car["weight"],
    }


def remove_car(session, car_id):
    car = session["cars"].pop(car_id, None)
    if car is None:
        return None, []
    removed = [run for run in session["runs"] if run["car_id"] == car_id]
    session["runs"] = [run for run in session["runs"] if run["car_id"] != car_id]
    return car, removed


def restore_car(session, car, runs):
    put_car(session, car)
    session["runs"].extend(runs)


def find_run(session, run_id):
    for run in session["runs"]:
        if run["run_id"] == run_id:
            return run
    return None


def add_run(session, run):
    if len(session["runs"]) >= MAX_RUNS:
        return False
    session["runs"].append(run)
    return True


def remove_run(session, run_id):
    for index, run in enumerate(session["runs"]):
        if run["run_id"] == run_id:
            del session["runs"][index]
            return run
    return None
