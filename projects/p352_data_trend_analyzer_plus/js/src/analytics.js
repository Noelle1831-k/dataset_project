"use strict";

const { sortedPoints } = require("./store");

function divTrunc(numerator, denominator) {
  if (denominator <= 0) {
    return 0;
  }
  if (numerator >= 0) {
    return Math.floor(numerator / denominator);
  }
  return -Math.floor(-numerator / denominator);
}

function computeStats(series) {
  const points = sortedPoints(series);
  if (points.length === 0) {
    return null;
  }
  let total = 0;
  let minimum = points[0].y;
  let maximum = points[0].y;
  for (const point of points) {
    const value = point.y;
    total += value;
    if (value < minimum) {
      minimum = value;
    }
    if (value > maximum) {
      maximum = value;
    }
  }
  const values = points.map((point) => point.y).sort((a, b) => a - b);
  const middle = Math.floor(values.length / 2);
  let median = 0;
  if (values.length % 2 === 1) {
    median = values[middle];
  } else {
    median = divTrunc(values[middle - 1] + values[middle], 2);
  }
  let deviation = 0;
  for (const value of values) {
    if (value >= median) {
      deviation += value - median;
    } else {
      deviation += median - value;
    }
  }
  const mean = divTrunc(total, values.length);
  const mad = divTrunc(deviation, values.length);
  return {
    n: values.length, sum: total, min: minimum, max: maximum,
    mean: mean, median: median, mad: mad,
  };
}

function computeTrend(series) {
  const points = sortedPoints(series);
  const count = points.length;
  if (count === 0) {
    return null;
  }
  let sumX = 0;
  let sumY = 0;
  let sumXX = 0;
  let sumXY = 0;
  for (const point of points) {
    sumX += point.x;
    sumY += point.y;
    sumXX += point.x * point.x;
    sumXY += point.x * point.y;
  }
  const numerator = count * sumXY - sumX * sumY;
  const denominator = count * sumXX - sumX * sumX;
  const slope = denominator <= 0 ? 0 : divTrunc(numerator * 1000, denominator);
  let direction = "FLAT";
  if (slope > 0) {
    direction = "UP";
  } else if (slope < 0) {
    direction = "DOWN";
  }
  return { n: count, slope: slope, direction: direction, points: points };
}

function forecast(series, steps) {
  const points = sortedPoints(series);
  if (points.length === 0) {
    return null;
  }
  const trend = computeTrend(series);
  const last = points[points.length - 1];
  const rows = [];
  for (let step = 1; step <= steps; step += 1) {
    const futureX = last.x + step;
    const futureY = last.y + divTrunc(trend.slope * step, 1000);
    rows.push({ x: futureX, y: futureY });
  }
  return rows;
}

module.exports = { divTrunc, computeStats, computeTrend, forecast };
