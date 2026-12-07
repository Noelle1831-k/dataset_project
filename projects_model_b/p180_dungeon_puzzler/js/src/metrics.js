"use strict";

// Payout statistics and every canonical output line.

const { STATE_SOLVED } = require("./domain");

function renderRow(room) {
  return (
    "ROW id=" + room.id + " tier=" + room.tier + " reward=" + room.reward +
    " state=" + room.state + " hints=" + room.hints + " payout=" + room.payout
  );
}

function computeMetrics(values) {
  const count = values.length;
  if (count === 0) {
    return { count: 0, meanX100: 0, median: 0, p90: 0, max: 0, min: 0 };
  }
  let total = 0;
  for (let i = 0; i < count; i += 1) total += values[i];
  const mid = Math.floor(count / 2);
  let median;
  if (count % 2 === 1) median = values[mid];
  else median = Math.floor((values[mid - 1] + values[mid]) / 2);
  const p90Index = Math.floor(((count - 1) * 90) / 100);
  return {
    count: count,
    meanX100: Math.floor((total * 100) / count),
    median: median,
    p90: values[p90Index],
    max: values[count - 1],
    min: values[0],
  };
}

function renderMetric(metrics) {
  return (
    "METRIC count=" + metrics.count + " mean_x100=" + metrics.meanX100 +
    " median=" + metrics.median + " p90=" + metrics.p90 +
    " max=" + metrics.max + " min=" + metrics.min
  );
}

function renderFilter(rooms) {
  const lines = ["OK FILTER count=" + rooms.length];
  for (const room of rooms) lines.push(renderRow(room));
  return lines;
}

function renderStats(registry) {
  const counts = registry.counts();
  const player = registry.player;
  const head =
    "OK STATS rooms=" + registry.rooms.size +
    " solved=" + counts[0] + " open=" + counts[1] + " locked=" + counts[2] +
    " score=" + player.score + " turns=" + player.turns +
    " hp=" + player.hp + " maxhp=" + player.maxhp;
  const values = Array.from(registry.rooms.values())
    .filter((room) => room.state === STATE_SOLVED)
    .map((room) => room.payout)
    .sort((left, right) => left - right);
  return [head, renderMetric(computeMetrics(values))];
}

module.exports = { renderRow, computeMetrics, renderMetric, renderFilter, renderStats };
