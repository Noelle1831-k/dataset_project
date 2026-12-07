"use strict";

function compareDue(left, right) {
  if (left.remaining !== right.remaining) {
    return left.remaining - right.remaining;
  }
  if (left.vid < right.vid) {
    return -1;
  }
  if (left.vid > right.vid) {
    return 1;
  }
  return 0;
}

function dueList(store, window) {
  const rows = [];
  for (const vehicle of store.allVehicles()) {
    const remaining = vehicle.nextDue - vehicle.odometer;
    if (remaining <= window) {
      rows.push({ remaining: remaining, vid: vehicle.vid,
        nextDue: vehicle.nextDue });
    }
  }
  rows.sort(compareDue);
  return rows;
}

function compareHistory(left, right) {
  if (left.mileage !== right.mileage) {
    return right.mileage - left.mileage;
  }
  return right.seq - left.seq;
}

function historyRows(vehicle) {
  const rows = vehicle.events.slice();
  rows.sort(compareHistory);
  return rows;
}

function vehicleForHistory(store, vid) {
  if (!store.find(vid)) {
    return null;
  }
  return store.find(vid);
}

function rangeContains(value, low, high) {
  return value >= low && value <= high;
}

module.exports = { dueList, historyRows, vehicleForHistory, rangeContains,
  compareDue, compareHistory };
