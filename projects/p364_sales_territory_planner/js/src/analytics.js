"use strict";

const { compareText } = require("./query");

function medianLower(values) {
  if (values.length === 0) {
    return 0;
  }
  values.sort((left, right) => left - right);
  const middle = Math.floor((values.length - 1) / 2);
  return values[middle];
}

function bestRegion(territories) {
  const totals = new Map();
  for (const territory of territories) {
    const current = totals.get(territory.region);
    totals.set(territory.region, (current === undefined ? 0 : current) + territory.revenue);
  }
  let winner = "NONE";
  let best = -1;
  const regions = Array.from(totals.keys()).sort(compareText);
  for (const region of regions) {
    const value = totals.get(region);
    if (value > best) {
      best = value;
      winner = region;
    }
  }
  return winner;
}

function computeStats(store) {
  const territories = store.values();
  const count = territories.length;
  let revenue = 0;
  let customers = 0;
  let quota = 0;
  let assigned = 0;
  const revenues = [];
  for (const territory of territories) {
    revenue += territory.revenue;
    customers += territory.customers;
    quota += territory.quota;
    revenues.push(territory.revenue);
    if (territory.isAssigned()) {
      assigned += 1;
    }
  }
  const attainment = quota === 0 ? 0 : Math.floor((revenue * 10000) / quota);
  const meanRev = count === 0 ? 0 : Math.floor(revenue / count);
  return {
    count,
    revenue,
    customers,
    quota,
    attainment,
    meanRev,
    medianRev: medianLower(revenues),
    topRegion: bestRegion(territories),
    assigned,
    unassigned: count - assigned,
  };
}

function statsLines(store) {
  const data = computeStats(store);
  return [
    "COUNT " + String(data.count),
    "REVENUE " + String(data.revenue),
    "CUSTOMERS " + String(data.customers),
    "QUOTA " + String(data.quota),
    "ATTAINMENT " + String(data.attainment),
    "MEAN_REV " + String(data.meanRev),
    "MEDIAN_REV " + String(data.medianRev),
    "TOP_REGION " + data.topRegion,
    "ASSIGNED " + String(data.assigned),
    "UNASSIGNED " + String(data.unassigned),
  ];
}

module.exports = { medianLower, bestRegion, computeStats, statsLines };
