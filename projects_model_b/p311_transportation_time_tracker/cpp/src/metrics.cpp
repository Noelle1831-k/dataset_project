#include "common.hpp"

using namespace std;
using namespace engine;

string met::formatTrip(const Trip &trip) {
    string actual = trip.actual_min < 0 ? "NA" : to_string(trip.actual_min);
    return "TRIP id=" + trip.tid + " mode=" + trip.mode + " status="
        + dom::statusName(trip.status) + " distance_m=" + to_string(trip.distance_m)
        + " base_min=" + to_string(trip.base_min) + " traffic_bps="
        + to_string(trip.traffic_bps) + " wait_min=" + to_string(trip.wait_min)
        + " estimate_min=" + to_string(trip.estimate_min) + " actual_min=" + actual;
}

string met::reportLine(const Registry &registry) {
    vector<Trip> trips = registry.allTrips();
    i64 totalDistance = 0;
    i64 totalEstimate = 0;
    i64 totalActual = 0;
    i64 late = 0;
    for (const Trip &trip : trips) {
        totalDistance += trip.distance_m;
        totalEstimate += trip.estimate_min;
        if (trip.status == 2) {
            totalActual += trip.actual_min;
            if (dom::isLate(trip)) {
                ++late;
            }
        }
    }
    i64 count = static_cast<i64>(trips.size());
    vector<size_t> status = registry.statusCounts();
    i64 planned = static_cast<i64>(status[0]);
    i64 active = static_cast<i64>(status[1]);
    i64 done = static_cast<i64>(status[2]);
    i64 avgDistance = count > 0 ? totalDistance / count : 0;
    i64 avgEstimate = count > 0 ? totalEstimate / count : 0;
    i64 avgActual = done > 0 ? totalActual / done : 0;
    return "REPORT trips=" + to_string(count) + " planned=" + to_string(planned)
        + " active=" + to_string(active) + " done=" + to_string(done)
        + " total_distance_m=" + to_string(totalDistance)
        + " avg_distance_m=" + to_string(avgDistance)
        + " total_estimate_min=" + to_string(totalEstimate)
        + " avg_estimate_min=" + to_string(avgEstimate)
        + " total_actual_min=" + to_string(totalActual)
        + " avg_actual_min=" + to_string(avgActual) + " late=" + to_string(late);
}
