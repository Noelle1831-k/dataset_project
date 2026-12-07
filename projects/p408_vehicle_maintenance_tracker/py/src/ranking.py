"""Deterministic multi-key ranking and normalized cost metrics."""


def cost_per_1000(vehicle):
    denominator = vehicle.odometer
    if denominator < 1:
        denominator = 1
    return (vehicle.total_cost * 1000) // denominator


def rank_key(vehicle):
    return (-vehicle.total_cost, -vehicle.service_count, vehicle.vid)


def ranked_vehicles(store, top):
    vehicles = store.all_vehicles()
    vehicles.sort(key=rank_key)
    if len(vehicles) > top:
        vehicles = vehicles[:top]
    return vehicles


def rank_row(rank, vehicle):
    return (rank, vehicle.vid, cost_per_1000(vehicle),
            vehicle.total_cost, vehicle.service_count)


def ranked_rows(store, top):
    vehicles = ranked_vehicles(store, top)
    rows = []
    index = 0
    for vehicle in vehicles:
        index += 1
        rows.append(rank_row(index, vehicle))
    return rows

