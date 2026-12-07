"""Entity containers, lookup, and initial state for maintenance tracking."""

MILE_CAP = 2000000000


class Event:
    __slots__ = ("seq", "mileage", "cost", "stype")

    def __init__(self, seq, mileage, cost, stype):
        self.seq = seq
        self.mileage = mileage
        self.cost = cost
        self.stype = stype


class Vehicle:
    __slots__ = ("vid", "interval", "odometer", "last_service", "next_due",
                 "total_cost", "service_count", "events")

    def __init__(self, vid, interval, odometer):
        self.vid = vid
        self.interval = interval
        self.odometer = odometer
        self.last_service = 0
        self.next_due = interval
        self.total_cost = 0
        self.service_count = 0
        self.events = []


class Store:
    def __init__(self):
        self.vehicles = {}
        self.actions = []
        self.next_seq = 1

    def find(self, vid):
        return self.vehicles.get(vid)

    def next_vehicle(self, vid, interval, odometer):
        return Vehicle(vid, interval, odometer)

    def insert(self, vehicle):
        self.vehicles[vehicle.vid] = vehicle

    def remove(self, vid):
        if vid in self.vehicles:
            del self.vehicles[vid]
            return True
        return False

    def all_vehicles(self):
        return list(self.vehicles.values())

    def next_event_seq(self):
        seq = self.next_seq
        self.next_seq += 1
        return seq

    def vehicle_count(self):
        count = 0
        for _ in self.vehicles:
            count += 1
        return count
