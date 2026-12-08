"""Predicate filtering, deterministic ordering, and top-K ranking."""


def due_key(vehicle, engine):
    """Build the fleet ordering key: urgency first, then id."""
    remaining, _status = engine.due_snapshot(vehicle)
    return (remaining, vehicle.id)


def sorted_by_due(vehicles, engine):
    """Order vehicles by remaining mileage and id, without mutation."""
    return sorted(vehicles, key=lambda vehicle: due_key(vehicle, engine))


def history_records(vehicle):
    """Return newest service records first, with sequence tie-breaking."""
    return sorted(vehicle.records, key=lambda record: -record.seq)


def in_year_range(vehicle, year_min, year_max):
    """Check an inclusive model-year predicate."""
    return year_min <= vehicle.year <= year_max


def matching_records(vehicle, kind):
    """Select all records, or only records of a requested service type."""
    if kind is None:
        return list(vehicle.records)
    return [record for record in vehicle.records if record.kind == kind]


def select_report_vehicles(vehicles, year_min, year_max, kind):
    """Filter the fleet by year window and optional service-type presence."""
    selected = []
    for vehicle in vehicles:
        if not in_year_range(vehicle, year_min, year_max):
            continue
        if kind is not None and not matching_records(vehicle, kind):
            continue
        selected.append(vehicle)
    return selected


def rank_leaderboard(vehicles, kind, limit):
    """Rank vehicles by matching service count, cost, then lexical id."""
    rows = []
    for vehicle in vehicles:
        records = matching_records(vehicle, kind)
        rows.append(
            {
                "id": vehicle.id,
                "services": len(records) if kind else vehicle.services,
                "cost": sum(record.cost for record in records)
                if kind
                else vehicle.cost,
            }
        )
    rows.sort(key=lambda row: (-row["services"], -row["cost"], row["id"]))
    return rows[:limit]


def collect_costs(vehicles, kind):
    """Flatten matching record costs for statistical rollups."""
    costs = []
    for vehicle in vehicles:
        costs.extend(record.cost for record in matching_records(vehicle, kind))
    return costs
