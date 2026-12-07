"use strict";

const { OUTLIER_DELTA } = require("./parser");
const { collectScores } = require("./query");

function summarize(records) {
  const count = records.length;
  if (count === 0) {
    return [0, 0, 0, 0, 0, 0, 0];
  }
  const scores = collectScores(records);
  scores.sort((left, right) => left - right);
  let totalScore = 0;
  let totalFrames = 0;
  for (const rec of records) {
    totalScore += rec.score;
    totalFrames += rec.frames;
  }
  const mean = Math.floor(totalScore / count);
  let median;
  if (count % 2 === 0) {
    median = Math.floor((scores[count / 2 - 1] + scores[count / 2]) / 2);
  } else {
    median = scores[(count - 1) / 2];
  }
  const low = scores[0];
  const high = scores[count - 1];
  let outliers = 0;
  for (const value of scores) {
    if (Math.abs(value - mean) > OUTLIER_DELTA) {
      outliers += 1;
    }
  }
  return [count, totalFrames, mean, median, low, high, outliers];
}

function formatStats(values) {
  return "STATS " + values.join(" ");
}

function planDrill(records, budget) {
  const items = [];
  for (const rec of records) {
    const cost = Math.floor(rec.frames / 100) + 1;
    items.push({ id: rec.id, cost, score: rec.score });
  }
  items.sort((left, right) => left.id - right.id);
  const n = items.length;
  const width = budget + 1;
  const values = [];
  const counts = [];
  for (let row = 0; row <= n; row += 1) {
    values.push(Array.from({ length: width }, () => 0));
    counts.push(Array.from({ length: width }, () => 0));
  }
  for (let i = 1; i <= n; i += 1) {
    const cost = items[i - 1].cost;
    const score = items[i - 1].score;
    for (let cap = 0; cap < width; cap += 1) {
      let bestValue = values[i - 1][cap];
      let bestCount = counts[i - 1][cap];
      if (cap >= cost) {
        const candValue = values[i - 1][cap - cost] + score;
        const candCount = counts[i - 1][cap - cost] + 1;
        if (candValue > bestValue || (candValue === bestValue && candCount < bestCount)) {
          bestValue = candValue;
          bestCount = candCount;
        }
      }
      values[i][cap] = bestValue;
      counts[i][cap] = bestCount;
    }
  }
  let cap = budget;
  const chosen = [];
  for (let i = n; i >= 1; i -= 1) {
    const cost = items[i - 1].cost;
    const score = items[i - 1].score;
    if (cap < cost) {
      continue;
    }
    const candValue = values[i - 1][cap - cost] + score;
    const candCount = counts[i - 1][cap - cost] + 1;
    if (candValue === values[i][cap] && candCount === counts[i][cap]) {
      chosen.push(items[i - 1].id);
      cap -= cost;
    }
  }
  chosen.reverse();
  return { value: values[n][budget], chosen };
}

function formatDrill(value, chosen) {
  if (chosen.length === 0) {
    return "DRILL 0 0 -";
  }
  return "DRILL " + value + " " + chosen.length + " " + chosen.join(",");
}

module.exports = { summarize, formatStats, planDrill, formatDrill };
