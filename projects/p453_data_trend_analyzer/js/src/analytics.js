"use strict";

const query = require("./query");

function trendMetrics(series, window) {
  const length = series.length();
  const width = window === 0 ? length : window;
  const start = length - width;
  const first = series.values[start];
  const last = series.values[length - 1];
  const delta = last - first;
  let gross = 0;
  let index = start + 1;
  while (index < length) {
    const diff = series.values[index] - series.values[index - 1];
    gross += Math.abs(diff);
    index += 1;
  }
  let score = 0;
  if (gross !== 0) {
    if (delta >= 0) {
      score = Math.floor((delta * 10000) / gross);
    } else {
      score = -Math.floor(((-delta) * 10000) / gross);
    }
  }
  const vol = Math.floor(gross / (width - 1));
  return {
    window: width, first, last, delta, gross, score, vol,
    dir: query.classify(score),
  };
}

function truncHalf(total) {
  if (total >= 0) {
    return Math.floor(total / 2);
  }
  return -Math.floor((-total) / 2);
}

function statistics(store) {
  const seriesCount = store.items.size;
  if (seriesCount === 0) {
    return {
      series: 0, points: 0, meanLen: 0, median: 0,
      up: 0, down: 0, flat: 0, best: 0, bestScore: 0,
    };
  }
  const points = store.totalPoints();
  const meanLen = Math.floor(points / seriesCount);
  const counts = { UP: 0, DOWN: 0, FLAT: 0 };
  const scored = [];
  for (const series of store.ordered()) {
    const metric = trendMetrics(series, 0);
    counts[metric.dir] += 1;
    scored.push({ series, metric });
  }
  const latest = Array.from(store.items.values())
    .map((series) => series.latest())
    .sort((left, right) => left - right);
  const middle = Math.floor(seriesCount / 2);
  let median = latest[middle];
  if (seriesCount % 2 === 0) {
    median = truncHalf(latest[middle - 1] + latest[middle]);
  }
  let best = scored[0];
  for (const candidate of scored) {
    if (candidate.metric.score > best.metric.score) {
      best = candidate;
    } else if (candidate.metric.score === best.metric.score) {
      if (candidate.metric.vol < best.metric.vol) {
        best = candidate;
      } else if (candidate.metric.vol === best.metric.vol &&
                 candidate.series.id < best.series.id) {
        best = candidate;
      }
    }
  }
  return {
    series: seriesCount, points, meanLen, median,
    up: counts.UP, down: counts.DOWN, flat: counts.FLAT,
    best: best.series.id, bestScore: best.metric.score,
  };
}

module.exports = { trendMetrics, truncHalf, statistics };
