"""Statistical rollups and canonical output line formatters."""
import domain


def format_trip(trip):
    """Render one trip row with an explicit missing-actual marker."""
    actual = "NA" if trip.actual_min < 0 else str(trip.actual_min)
    return (
        "TRIP id={} mode={} status={} distance_m={} base_min={} "
        "traffic_bps={} wait_min={} estimate_min={} actual_min={}"
    ).format(trip.tid, trip.mode, domain.status_name(trip.status),
             trip.distance_m, trip.base_min, trip.traffic_bps,
             trip.wait_min, trip.estimate_min, actual)


def report_line(registry):
    """Compute integer totals, floor averages and late-trip counts."""
    trips = registry.all_trips()
    total_distance = 0
    total_estimate = 0
    total_actual = 0
    late = 0
    for trip in trips:
        total_distance += trip.distance_m
        total_estimate += trip.estimate_min
        if trip.status == domain.STATUS_DONE:
            total_actual += trip.actual_min
            if domain.is_late(trip):
                late += 1
    count = len(trips)
    planned, active, done = registry.status_counts()
    avg_distance = total_distance // count if count > 0 else 0
    avg_estimate = total_estimate // count if count > 0 else 0
    avg_actual = total_actual // done if done > 0 else 0
    return (
        "REPORT trips={} planned={} active={} done={} total_distance_m={} "
        "avg_distance_m={} total_estimate_min={} avg_estimate_min={} "
        "total_actual_min={} avg_actual_min={} late={}"
    ).format(count, planned, active, done, total_distance, avg_distance,
             total_estimate, avg_estimate, total_actual, avg_actual, late)
