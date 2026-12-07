"use strict";

const { METRIC_ORDER } = require("./domain");

function averageMetric(user, metric) {
  let total = 0;
  let count = 0;
  for (const record of user.records) {
    if (record.metric === metric) {
      total += record.value;
      count += 1;
    }
  }
  return count > 0 ? Math.floor(total / count) : 0;
}

function metricCounts(user) {
  const counts = {};
  for (const metric of METRIC_ORDER) {
    counts[metric] = 0;
  }
  for (const record of user.records) {
    counts[record.metric] += 1;
  }
  return counts;
}

function median(values) {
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

function percentile(values, basisPoints) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  const index = Math.floor((ordered.length - 1) * basisPoints / 10000);
  return ordered[index];
}

function riskScore(averages, counts) {
  const stress = counts.stress > 0 ? averages.stress : 0;
  const sleep = counts.sleep > 0 ? averages.sleep : 480;
  const steps = counts.steps > 0 ? averages.steps : 8000;
  const sleepPenalty = Math.floor(Math.abs(sleep - 480) / 60) * 5;
  const stepsPenalty = Math.floor(Math.max(0, 8000 - steps) / 400);
  return Math.min(100, stress + sleepPenalty + stepsPenalty);
}

function buildReport(user) {
  const averages = {};
  for (const metric of METRIC_ORDER) {
    averages[metric] = averageMetric(user, metric);
  }
  const counts = metricCounts(user);
  const risk = riskScore(averages, counts);
  return "REPORT id=" + user.uid + " name=" + user.name + " age=" + user.age +
    " logs=" + user.records.length + " risk=" + risk +
    " steps=" + averages.steps + " sleep=" + averages.sleep +
    " nutrition=" + averages.nutrition + " stress=" + averages.stress +
    " exercise=" + averages.exercise;
}

function formatRank(rank, user, metric, average) {
  return "RANK rank=" + rank + " id=" + user.uid + " name=" + user.name +
    " avg=" + average;
}

module.exports = {
  averageMetric, metricCounts, median, percentile, riskScore, buildReport, formatRank,
};
