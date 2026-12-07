"use strict";

const { countByVerdict } = require("./query");

function medianOf(values) {
  const n = values.length;
  if (n === 0) {
    return 0;
  }
  const ordered = values.slice();
  ordered.sort((a, b) => a - b);
  if (n % 2 === 1) {
    return ordered[Math.floor(n / 2)];
  }
  return ordered[Math.floor(n / 2) - 1];
}

function summarize(store) {
  const runs = store.runs;
  const n = runs.length;
  let rateSum = 0;
  let absDeltaSum = 0;
  let activationSum = 0;
  const rates = [];
  for (const rec of runs) {
    rateSum += rec.rate;
    const delta = rec.deltaE;
    if (delta < 0) {
      absDeltaSum += -delta;
    } else {
      absDeltaSum += delta;
    }
    activationSum += rec.activation;
    rates.push(rec.rate);
  }
  let meanRate = 0;
  let meanActivation = 0;
  let maxRate = 0;
  let minRate = 0;
  let maxActivation = 0;
  let minActivation = 0;
  let firstId = 0;
  let lastId = 0;
  if (n > 0) {
    meanRate = Math.floor(rateSum / n);
    meanActivation = Math.floor(activationSum / n);
    maxRate = Math.max.apply(null, rates);
    minRate = Math.min.apply(null, rates);
    const activations = runs.map((rec) => rec.activation);
    maxActivation = Math.max.apply(null, activations);
    minActivation = Math.min.apply(null, activations);
    firstId = runs[0].runId;
    lastId = runs[runs.length - 1].runId;
  }
  const verdicts = countByVerdict(store);
  return {
    count: n,
    firstId: firstId,
    lastId: lastId,
    rateSum: rateSum,
    absDeltaSum: absDeltaSum,
    activationSum: activationSum,
    meanRate: meanRate,
    meanActivation: meanActivation,
    medianRate: medianOf(rates),
    maxRate: maxRate,
    minRate: minRate,
    maxActivation: maxActivation,
    minActivation: minActivation,
    exergic: verdicts[0],
    endergic: verdicts[1],
    neutral: verdicts[2]
  };
}

function formatStats(stats) {
  const lines = [];
  lines.push("STATS " + stats.count);
  lines.push("ID " + stats.firstId + " " + stats.lastId);
  lines.push("SUM " + stats.rateSum + " " + stats.absDeltaSum + " " + stats.activationSum);
  lines.push("MEAN " + stats.meanRate + " " + stats.meanActivation);
  lines.push("MEDIAN " + stats.medianRate);
  lines.push("MAX " + stats.maxRate + " " + stats.maxActivation);
  lines.push("MIN " + stats.minRate + " " + stats.minActivation);
  lines.push("VERD " + stats.exergic + " " + stats.endergic + " " + stats.neutral);
  return lines;
}

function formatRun(rec) {
  return "RUN " + rec.runId + " " + rec.reactant + " " + rec.catalyst + " " +
    rec.deltaE + " " + rec.activation + " " + rec.rate + " " +
    rec.yieldPct + " " + rec.verdict;
}

module.exports = { medianOf, summarize, formatStats, formatRun };
