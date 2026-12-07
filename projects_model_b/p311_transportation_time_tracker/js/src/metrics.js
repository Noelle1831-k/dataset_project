"use strict";

const domain = require("./domain");

function formatTrip(trip) {
  const actual = trip.actualMin < 0 ? "NA" : String(trip.actualMin);
  return "TRIP id=" + trip.tid + " mode=" + trip.mode + " status="
    + domain.statusName(trip.status) + " distance_m=" + trip.distanceM
    + " base_min=" + trip.baseMin + " traffic_bps=" + trip.trafficBps
    + " wait_min=" + trip.waitMin + " estimate_min=" + trip.estimateMin
    + " actual_min=" + actual;
}

function evaluateMetrics(registry) {
  const trips = registry.allTrips();
  let totalDistance = 0;
  let totalEstimate = 0;
  let totalActual = 0;
  let late = 0;
  for (const trip of trips) {
    totalDistance += trip.distanceM;
    totalEstimate += trip.estimateMin;
    if (trip.status === domain.STATUS_DONE) {
      totalActual += trip.actualMin;
      if (domain.isLate(trip)) {
        late += 1;
      }
    }
  }
  const count = trips.length;
  const [planned, active, done] = registry.statusCounts();
  return {
    count,
    planned,
    active,
    done,
    totalDistance,
    avgDistance: count > 0 ? Math.floor(totalDistance / count) : 0,
    totalEstimate,
    avgEstimate: count > 0 ? Math.floor(totalEstimate / count) : 0,
    totalActual,
    avgActual: done > 0 ? Math.floor(totalActual / done) : 0,
    late,
  };
}

function formatReport(stats) {
  return "REPORT trips=" + stats.count + " planned=" + stats.planned
    + " active=" + stats.active + " done=" + stats.done
    + " total_distance_m=" + stats.totalDistance
    + " avg_distance_m=" + stats.avgDistance
    + " total_estimate_min=" + stats.totalEstimate
    + " avg_estimate_min=" + stats.avgEstimate
    + " total_actual_min=" + stats.totalActual
    + " avg_actual_min=" + stats.avgActual + " late=" + stats.late;
}

function renderSummary(registry) {
  return formatReport(evaluateMetrics(registry));
}

module.exports = { formatTrip, evaluateMetrics, formatReport, renderSummary };
