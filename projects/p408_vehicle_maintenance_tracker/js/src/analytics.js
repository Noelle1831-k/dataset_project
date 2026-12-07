"use strict";

function medianCost(events) {
  if (events.length === 0) {
    return 0;
  }
  const costs = [];
  for (const event of events) {
    costs.push(event.cost);
  }
  costs.sort(function (left, right) {
    return left - right;
  });
  const middle = Math.floor(costs.length / 2);
  if (costs.length % 2 === 1) {
    return costs[middle];
  }
  return Math.floor((costs[middle - 1] + costs[middle]) / 2);
}

function historySummary(vehicle) {
  const count = vehicle.events.length;
  const total = vehicle.totalCost;
  let average = 0;
  if (count > 0) {
    average = Math.floor(total / count);
  }
  let lastType = "NONE";
  if (count > 0) {
    lastType = vehicle.events[count - 1].stype;
  }
  return { count: count, total: total, average: average,
    median: medianCost(vehicle.events), lastType: lastType };
}

function historyHeader(vehicle) {
  const summary = historySummary(vehicle);
  return "HIST " + vehicle.vid + " " + summary.count + " " + summary.total +
    " " + summary.average + " " + summary.median + " " + summary.lastType;
}

function fleetSummary(store) {
  let events = 0;
  let cost = 0;
  for (const vehicle of store.allVehicles()) {
    events += vehicle.serviceCount;
    cost += vehicle.totalCost;
  }
  let average = 0;
  if (events > 0) {
    average = Math.floor(cost / events);
  }
  return { events: events, cost: cost, average: average };
}

function rankHeader(shown, store) {
  const summary = fleetSummary(store);
  return "RANK " + shown + " " + summary.events + " " + summary.cost + " " +
    summary.average;
}

module.exports = { medianCost, historySummary, historyHeader, fleetSummary,
  rankHeader };
