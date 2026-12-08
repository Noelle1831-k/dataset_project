"""Domain entities, status constants, scoring rules and invariant checks."""

MODES = ("bus", "train", "taxi")

STATUS_ACTIVE = "ACTIVE"
STATUS_DELAYED = "DELAYED"
STATUS_FULL = "FULL"
STATUS_IDLE = "IDLE"
STATUSES = (STATUS_ACTIVE, STATUS_DELAYED, STATUS_FULL, STATUS_IDLE)

DELAY_ALERT_SEC = 300
MIN_STOP_INDEX = 0
MAX_STOP_INDEX = 999
MIN_DELAY_SEC = -600
MAX_DELAY_SEC = 3600
CAP_MIN = 1
CAP_MAX = 200

SCORE_BASE = 10000
LOAD_DIVISOR = 4
DELAY_FACTOR = 4
DELAY_PENALTY_CAP = 4000


class Vehicle:
    """Mutable registry record for a single transit vehicle."""

    __slots__ = ("vid", "mode", "route", "capacity", "stop_index",
                 "delay_sec", "passengers")

    def __init__(self, vid, mode, route, capacity):
        self.vid = vid
        self.mode = mode
        self.route = route
        self.capacity = capacity
        self.stop_index = 0
        self.delay_sec = 0
        self.passengers = 0

    def clone(self):
        """Return a detached copy used for journal snapshots."""
        copy = Vehicle(self.vid, self.mode, self.route, self.capacity)
        copy.stop_index = self.stop_index
        copy.delay_sec = self.delay_sec
        copy.passengers = self.passengers
        return copy


def status_of(vehicle):
    """Derive display status; FULL outranks DELAYED which outranks IDLE."""
    if vehicle.passengers >= vehicle.capacity:
        return STATUS_FULL
    if vehicle.delay_sec > DELAY_ALERT_SEC:
        return STATUS_DELAYED
    if vehicle.passengers == 0:
        return STATUS_IDLE
    return STATUS_ACTIVE


def load_penalty(vehicle):
    """Integer basis-point penalty for crowding."""
    if vehicle.capacity <= 0:
        return DELAY_PENALTY_CAP
    return (vehicle.passengers * SCORE_BASE // vehicle.capacity) // LOAD_DIVISOR


def delay_penalty(vehicle):
    """Penalty for lateness in seconds; early vehicles are never punished."""
    if vehicle.delay_sec <= 0:
        return 0
    raw = vehicle.delay_sec * DELAY_FACTOR
    return raw if raw < DELAY_PENALTY_CAP else DELAY_PENALTY_CAP


def score_of(vehicle):
    """Reliability score in basis points clamped to [0, 10000]."""
    total = SCORE_BASE - load_penalty(vehicle) - delay_penalty(vehicle)
    return 0 if total < 0 else total


def passengers_fit(vehicle, passengers):
    """Invariant guard: load must fit inside the vehicle capacity."""
    return 0 <= passengers <= vehicle.capacity
