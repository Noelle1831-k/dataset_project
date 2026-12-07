"use strict";

const { countLines } = require("./query");
const { MODES } = require("./store");

function modeRow(store, mode) {
  let count = 0;
  let capacitySum = 0;
  let fareSum = 0;
  for (const vehicle of store.allItems()) {
    if (vehicle.mode !== mode) {
      continue;
    }
    count += 1;
    capacitySum += vehicle.capacity;
    fareSum += vehicle.fare;
  }
  return [count, capacitySum, fareSum];
}

function aggregate(store) {
  const vehicles = store.allItems();
  const total = vehicles.length;
  let capacity = 0;
  let fareSum = 0;
  for (const vehicle of vehicles) {
    capacity += vehicle.capacity;
    fareSum += vehicle.fare;
  }
  const mean = total === 0 ? 0 : Math.floor(fareSum / total);
  const fares = vehicles.map((vehicle) => vehicle.fare).sort((a, b) => a - b);
  const median = total === 0 ? 0 : fares[Math.floor((total - 1) / 2)];
  const modes = {};
  for (const mode of MODES) {
    modes[mode] = modeRow(store, mode);
  }
  return {
    count: total,
    capacity,
    fareSum,
    mean,
    median,
    lines: countLines(store),
    modes,
  };
}

function statsCommand(store) {
  const report = aggregate(store);
  const lines = [
    "COUNT " + report.count,
    "TOTAL_CAPACITY " + report.capacity,
    "FARE_SUM " + report.fareSum,
    "FARE_MEAN " + report.mean,
    "FARE_MEDIAN " + report.median,
    "LINES " + report.lines,
  ];
  for (const mode of MODES) {
    const row = report.modes[mode];
    lines.push(`MODE ${mode} ${row[0]} ${row[1]} ${row[2]}`);
  }
  return lines.join("\n");
}

module.exports = { aggregate, statsCommand };
