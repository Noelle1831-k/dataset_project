"use strict";

const SCORE_CAP = 10000;

function bonusOf(goals, shots) {
  if (shots <= 0) {
    return 0;
  }
  return Math.floor((goals * 1000) / shots);
}

function penaltyOf(minutes) {
  if (minutes > 90) {
    const extra = minutes - 90;
    return Math.min(250, extra * 5);
  }
  if (minutes < 30) {
    const short = 30 - minutes;
    return Math.min(150, short * 5);
  }
  return 0;
}

function scoreOf(goals, assists, minutes, shots) {
  let raw = goals * 420 + assists * 180 + shots * 45;
  raw += bonusOf(goals, shots);
  raw -= penaltyOf(minutes);
  if (raw < 0) {
    return 0;
  }
  if (raw > SCORE_CAP) {
    return SCORE_CAP;
  }
  return raw;
}

function tierOf(score) {
  if (score >= 6500) {
    return "ELITE";
  }
  if (score >= 4500) {
    return "STRONG";
  }
  if (score >= 3000) {
    return "SOLID";
  }
  if (score >= 1500) {
    return "AVERAGE";
  }
  return "POOR";
}

function meanOf(values) {
  if (values.length === 0) {
    return 0;
  }
  let total = 0;
  for (let idx = 0; idx < values.length; idx += 1) {
    total += values[idx];
  }
  return Math.floor(total / values.length);
}

function medianOf(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  const size = ordered.length;
  const mid = Math.floor(size / 2);
  if (size % 2 === 1) {
    return ordered[mid];
  }
  return Math.floor((ordered[mid - 1] + ordered[mid]) / 2);
}

function statsOf(records) {
  const values = [];
  let elite = 0;
  let goals = 0;
  for (let idx = 0; idx < records.length; idx += 1) {
    const rec = records[idx];
    const score = scoreOf(rec.goals, rec.assists, rec.minutes, rec.shots);
    values.push(score);
    goals += rec.goals;
    if (tierOf(score) === "ELITE") {
      elite += 1;
    }
  }
  let total = 0;
  for (let idx = 0; idx < values.length; idx += 1) {
    total += values[idx];
  }
  let peak = 0;
  let low = 0;
  if (values.length > 0) {
    peak = values[0];
    low = values[0];
    for (let idx = 1; idx < values.length; idx += 1) {
      if (values[idx] > peak) {
        peak = values[idx];
      }
      if (values[idx] < low) {
        low = values[idx];
      }
    }
  }
  return {
    records: values.length,
    total: total,
    mean: meanOf(values),
    median: medianOf(values),
    max: peak,
    min: low,
    elite: elite,
    goals: goals,
  };
}

function formatStats(athletes, agg) {
  const parts = [
    "STATS",
    "athletes=" + athletes,
    "records=" + agg.records,
    "total=" + agg.total,
    "mean=" + agg.mean,
    "median=" + agg.median,
    "max=" + agg.max,
    "min=" + agg.min,
    "elite=" + agg.elite,
  ];
  return parts.join(" ");
}

module.exports = { bonusOf, penaltyOf, scoreOf, tierOf, meanOf, medianOf, statsOf, formatStats };
