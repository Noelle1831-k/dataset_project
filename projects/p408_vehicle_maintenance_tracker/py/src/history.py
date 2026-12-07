"""Rollback journal with inverse snapshots for each successful mutation."""

KIND_ADD = "ADD"
KIND_SERVICE = "SERVICE"
KIND_DRIVE = "DRIVE"


class Action:
    __slots__ = ("kind", "vid", "odometer", "last_service", "next_due",
                 "total_cost", "event_count")

    def __init__(self, kind, vid):
        self.kind = kind
        self.vid = vid
        self.odometer = 0
        self.last_service = 0
        self.next_due = 0
        self.total_cost = 0
        self.event_count = 0


def snapshot(kind, vehicle):
    action = Action(kind, vehicle.vid)
    action.odometer = vehicle.odometer
    action.last_service = vehicle.last_service
    action.next_due = vehicle.next_due
    action.total_cost = vehicle.total_cost
    action.event_count = vehicle.service_count
    return action


def record_add(store, vehicle):
    store.actions.append(Action(KIND_ADD, vehicle.vid))


def record_service(store, vehicle):
    store.actions.append(snapshot(KIND_SERVICE, vehicle))


def record_drive(store, vehicle):
    store.actions.append(snapshot(KIND_DRIVE, vehicle))


def undo(store):
    if len(store.actions) == 0:
        return None
    action = store.actions.pop()
    if action.kind == KIND_ADD:
        store.remove(action.vid)
        return action.kind
    vehicle = store.find(action.vid)
    if vehicle is None:
        return None
    vehicle.odometer = action.odometer
    vehicle.last_service = action.last_service
    vehicle.next_due = action.next_due
    vehicle.total_cost = action.total_cost
    vehicle.service_count = action.event_count
    if action.kind == KIND_SERVICE and len(vehicle.events) > 0:
        vehicle.events.pop()
    return action.kind
