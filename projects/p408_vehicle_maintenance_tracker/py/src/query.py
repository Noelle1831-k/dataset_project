"""Filtering, range scans, and deterministic history ordering."""


def due_list(store, window):
    rows = []
    for vehicle in store.all_vehicles():
        remaining = vehicle.next_due - vehicle.odometer
        if remaining <= window:
            rows.append((remaining, vehicle.vid, vehicle.next_due))
    rows.sort(key=lambda row: (row[0], row[1]))
    return rows


def history_rows(vehicle):
    rows = list(vehicle.events)
    rows.sort(key=lambda event: (event.mileage, event.seq), reverse=True)
    return rows


def vehicle_for_history(store, vid):
    vehicle = store.find(vid)
    if vehicle is None:
        return None
    return vehicle


def range_contains(value, low, high):
    return low <= value <= high
