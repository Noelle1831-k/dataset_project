"""State transitions for vehicle registration, service, and driving."""

from store import MILE_CAP, Event
from history import record_add, record_service, record_drive

COST_CAP = 1000000000000


def due_status(vehicle):
    remaining = vehicle.next_due - vehicle.odometer
    if remaining <= 0:
        return "DUE"
    if remaining <= 500:
        return "SOON"
    return "OK"


def add_vehicle(store, vid, interval, odometer):
    if store.find(vid) is not None:
        return "DUP", None
    vehicle = store.next_vehicle(vid, interval, odometer)
    store.insert(vehicle)
    record_add(store, vehicle)
    return None, vehicle


def service_vehicle(store, vid, mileage, cost, stype):
    vehicle = store.find(vid)
    if vehicle is None:
        return "NOENT", None
    if mileage < vehicle.odometer:
        return "RANGE", None
    if vehicle.total_cost + cost > COST_CAP:
        return "RANGE", None
    record_service(store, vehicle)
    event = Event(store.next_event_seq(), mileage, cost, stype)
    vehicle.events.append(event)
    vehicle.odometer = mileage
    vehicle.last_service = mileage
    vehicle.next_due = mileage + vehicle.interval
    vehicle.total_cost += cost
    vehicle.service_count += 1
    return None, vehicle


def drive_vehicle(store, vid, miles):
    vehicle = store.find(vid)
    if vehicle is None:
        return "NOENT", None
    if vehicle.odometer + miles > MILE_CAP:
        return "RANGE", None
    record_drive(store, vehicle)
    vehicle.odometer += miles
    return None, vehicle
