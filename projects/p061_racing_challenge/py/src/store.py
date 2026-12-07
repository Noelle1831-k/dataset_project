"""Fixed track/vehicle catalogs and the mutable garage state."""

MAX_DRIVERS = 16
MAX_SNAPSHOTS = 32
NO_TIME = -1

TRACK_ROWS = (
    ("city", 900, 120),
    ("desert", 1120, 260),
    ("alpine", 1300, 200),
    ("coast", 1010, 150),
)

VEHICLE_ROWS = (
    ("bolt", 20, 90, 40),
    ("comet", -30, 130, 60),
    ("titan", 70, 80, 30),
    ("viper", -60, 160, 70),
)


def track_row(name):
    for row in TRACK_ROWS:
        if row[0] == name:
            return {"id": row[0], "base_ms": row[1], "hazard_bp": row[2]}
    return None


def vehicle_row(name):
    for row in VEHICLE_ROWS:
        if row[0] == name:
            return {"id": row[0], "pace": row[1], "power": row[2],
                    "capacity": row[3]}
    return None


def new_driver(did, vehicle, skill, consistency):
    return {
        "id": did,
        "vehicle": vehicle,
        "skill": skill,
        "consistency": consistency,
        "boost": 0,
        "runs": 0,
        "best_total": NO_TIME,
        "best_lap": NO_TIME,
        "clean_laps": 0,
    }


def new_garage():
    return {"track": None, "laps": 0, "drivers": [], "snapshots": []}


def find_driver(garage, did):
    for drv in garage["drivers"]:
        if drv["id"] == did:
            return drv
    return None


def index_driver(garage, did):
    for i in range(len(garage["drivers"])):
        if garage["drivers"][i]["id"] == did:
            return i
    return NO_TIME


def add_driver(garage, drv):
    if len(garage["drivers"]) >= MAX_DRIVERS:
        return False
    garage["drivers"].append(drv)
    return True


def remove_driver(garage, did):
    idx = index_driver(garage, did)
    if idx < 0:
        return False
    garage["drivers"].pop(idx)
    return True
