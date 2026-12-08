"use strict";

function meanFloor(values) {
  if (values.length === 0) {
    return 0;
  }
  let total = 0;
  for (const value of values) {
    total += value;
  }
  return Math.floor(total / values.length);
}

function lowerMedian(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  return ordered[Math.floor((ordered.length - 1) / 2)];
}

function percentile90(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  let index = Math.floor((9 * ordered.length + 9) / 10) - 1;
  if (index < 0) {
    index = 0;
  }
  return ordered[index];
}

function evaluateMetrics(cars) {
  const scores = cars.map((car) => car.score);
  const distances = cars.map((car) => car.dist);
  return {
    count: cars.length,
    meanScore: meanFloor(scores),
    medianScore: lowerMedian(scores),
    p90Score: percentile90(scores),
    meanDistance: meanFloor(distances),
  };
}

function carLine(car) {
  return "CAR id=" + car.cid + " team=" + car.team + " speed=" + car.speed +
    " grip=" + car.grip + " boost=" + car.boost + " mode=" + car.mode +
    " aggression=" + car.aggression + " dist=" + car.dist + " lap=" + car.lap +
    " energy=" + car.energy + " score=" + car.score + " status=" + car.status +
    " pos=" + car.finishPos;
}

function rankLine(rank, car) {
  return "RANK n=" + rank + " id=" + car.cid + " team=" + car.team +
    " score=" + car.score + " dist=" + car.dist + " lap=" + car.lap +
    " energy=" + car.energy + " status=" + car.status + " pos=" + car.finishPos;
}

function metricLine(summary) {
  return "METRIC count=" + summary.count + " mean_score=" + summary.meanScore +
    " median_score=" + summary.medianScore + " p90_score=" + summary.p90Score +
    " mean_distance=" + summary.meanDistance;
}

module.exports = { evaluateMetrics, carLine, rankLine, metricLine, percentile90 };
