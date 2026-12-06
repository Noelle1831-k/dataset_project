"use strict";

const CAP = 20000;

function baseWeight(sev) {
  return 5 * sev * (sev + 1);
}

function srcCounts(events) {
  const counts = {};
  for (const ev of events) {
    const prev = counts[ev.src] || 0;
    counts[ev.src] = prev + 1;
  }
  return counts;
}

function riskHundredths(ev, counts) {
  const weight = baseWeight(ev.sev);
  let score = 100 * weight + 200 * ev.count + 10 * (100 - ev.conf);
  if ((counts[ev.src] || 0) >= 3) {
    score = Math.floor((score * 21 + 10) / 20);
  }
  if (score > CAP) {
    score = CAP;
  }
  if (score < 0) {
    score = 0;
  }
  return score;
}

function levelOf(score) {
  if (score < 4000) {
    return "LOW";
  }
  if (score < 9000) {
    return "MOD";
  }
  if (score < 14000) {
    return "HIGH";
  }
  return "CRIT";
}

function pad2(value) {
  return value < 10 ? `0${value}` : `${value}`;
}

function fmtHundredths(score) {
  const sign = score < 0 ? "-" : "";
  const abs = Math.abs(score);
  return `${sign}${Math.floor(abs / 100)}.${pad2(abs % 100)}`;
}

function aggregate(events) {
  if (events.length === 0) {
    return { n: 0, avg: 0, high: 0, low: 0, uniq: 0 };
  }
  const counts = srcCounts(events);
  let total = 0;
  let high = 0;
  let low = -1;
  for (const ev of events) {
    const score = riskHundredths(ev, counts);
    total += score;
    if (score > high) {
      high = score;
    }
    if (low < 0 || score < low) {
      low = score;
    }
  }
  const n = events.length;
  const avg = Math.floor((2 * total + n) / (2 * n));
  return { n, avg, high, low, uniq: Object.keys(counts).length };
}

module.exports = {
  baseWeight,
  srcCounts,
  riskHundredths,
  levelOf,
  fmtHundredths,
  aggregate,
};
