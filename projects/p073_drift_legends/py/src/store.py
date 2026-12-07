"""Static car/track tables, session state and archived run storage."""

CARS = [
    {"id": "ae86", "grip": 620, "power": 130, "mass": 940},
    {"id": "rx7", "grip": 700, "power": 280, "mass": 1180},
    {"id": "silvia", "grip": 660, "power": 205, "mass": 1060},
    {"id": "supra", "grip": 640, "power": 320, "mass": 1420},
]

TRACKS = [
    {"id": "coastline", "bonus": 0, "corners": [(42, 3), (55, 5), (38, 2), (62, 6), (48, 4)]},
    {"id": "harbor", "bonus": 120, "corners": [(35, 2), (50, 4), (68, 7), (44, 3)]},
    {"id": "canyon", "bonus": 60, "corners": [(58, 6), (40, 3), (70, 8), (36, 2), (52, 5), (46, 4)]},
    {"id": "nightfall", "bonus": 200, "corners": [(64, 7), (30, 2), (54, 5), (72, 9), (41, 3)]},
]

UNDO_DEPTH = 48
RUN_LIMIT = 512


def find_car(car_id):
    for car in CARS:
        if car["id"] == car_id:
            return car
    return None


def find_track(track_id):
    for track in TRACKS:
        if track["id"] == track_id:
            return track
    return None


def corner_of(track, index):
    corners = track["corners"]
    return corners[index % len(corners)]


def new_session(car, track, fuel):
    return {
        "car": car["id"],
        "track": track["id"],
        "fuel_cap": fuel,
        "fuel": fuel,
        "grip_bp": 10000,
        "power_bp": 10000,
        "weight_bp": 10000,
        "score": 0,
        "combo": 0,
        "max_combo": 0,
        "drifts": 0,
        "corner_index": 0,
        "history": [],
    }


def snapshot(session, kind):
    return {
        "kind": kind,
        "score": session["score"],
        "combo": session["combo"],
        "max_combo": session["max_combo"],
        "fuel": session["fuel"],
        "drifts": session["drifts"],
        "corner_index": session["corner_index"],
        "grip_bp": session["grip_bp"],
        "power_bp": session["power_bp"],
        "weight_bp": session["weight_bp"],
    }


def push_history(session, record):
    stack = session["history"]
    if len(stack) >= UNDO_DEPTH:
        del stack[0]
    stack.append(record)


class Garage:
    def __init__(self):
        self.runs = []
        self.next_id = 1

    def archive(self, run):
        if len(self.runs) >= RUN_LIMIT:
            return None
        entry = dict(run)
        entry["run_id"] = self.next_id
        if len(self.runs) < RUN_LIMIT:
            self.next_id += 1
        self.runs.append(entry)
        return entry

    def drop(self, run_id):
        for pos, run in enumerate(self.runs):
            if run["run_id"] == run_id:
                return self.runs.pop(pos)
        return None
