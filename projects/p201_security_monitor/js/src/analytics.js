"use strict";

const { BAND_CRITICAL, BAND_HIGH, BAND_LOW, BAND_MEDIUM, riskBand, riskScore } = require("./store");

function lowerMedian(values) {
  if (values.length === 0) {
    return 0;
  }
  values.sort((left, right) => left - right);
  const index = Math.floor((values.length - 1) / 2);
  return values[index];
}

function bandCounter(flows) {
  const counts = {};
  counts[BAND_CRITICAL] = 0;
  counts[BAND_HIGH] = 0;
  counts[BAND_MEDIUM] = 0;
  counts[BAND_LOW] = 0;
  for (let i = 0; i < flows.length; i += 1) {
    const band = riskBand(riskScore(flows[i]));
    counts[band] += 1;
  }
  return counts;
}

function statReport(store) {
  const flows = store.allFlows();
  const count = flows.length;
  if (count === 0) {
    return "STAT 0 0 0 0 0 0 0 0 0";
  }
  let total = 0;
  let maxScore = 0;
  const sizes = [];
  for (let i = 0; i < count; i += 1) {
    const flow = flows[i];
    total += flow.bytes;
    sizes.push(flow.bytes);
    const score = riskScore(flow);
    if (score > maxScore) {
      maxScore = score;
    }
  }
  const mean = Math.floor(total / count);
  const median = lowerMedian(sizes);
  const counts = bandCounter(flows);
  return (
    "STAT " +
    count +
    " " +
    total +
    " " +
    mean +
    " " +
    median +
    " " +
    maxScore +
    " " +
    counts[BAND_CRITICAL] +
    " " +
    counts[BAND_HIGH] +
    " " +
    counts[BAND_MEDIUM] +
    " " +
    counts[BAND_LOW]
  );
}

module.exports = { lowerMedian, bandCounter, statReport };
