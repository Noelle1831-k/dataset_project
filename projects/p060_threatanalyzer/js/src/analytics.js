"use strict";

const parser = require("./parser");

function meanFloor(total, count) {
  if (count <= 0) {
    return 0;
  }
  return Math.floor(total / count);
}

function medianConfidence(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function collect(store) {
  const total = store.count();
  let openCount = 0;
  let highCount = 0;
  let severitySum = 0;
  let confidenceSum = 0;
  const confidences = [];
  for (const record of store.items) {
    if (record.status === 0) {
      openCount += 1;
    }
    if (record.severity >= 4 && record.confidence >= 8000) {
      highCount += 1;
    }
    severitySum += record.severity;
    confidenceSum += record.confidence;
    confidences.push(record.confidence);
  }
  return {
    total,
    open: openCount,
    high: highCount,
    avgSevX100: meanFloor(severitySum * 100, total),
    avgConf: meanFloor(confidenceSum, total),
    medianConf: medianConfidence(confidences),
  };
}

function stats(store, args) {
  if (!parser.exactArgs(args, 0)) {
    return ["ERR ARGS"];
  }
  const result = collect(store);
  return [
    "STATS " + result.total + " " + result.open + " " + result.high + " "
      + result.avgSevX100 + " " + result.avgConf + " " + result.medianConf,
  ];
}

module.exports = { meanFloor, medianConfidence, collect, stats };
