"use strict";

const domain = require("./domain");
const { lapsOf, sortCars } = require("./search");

function integerMean(values) {
  const total = values.reduce((sum, value) => sum + value, 0);
  return Math.floor(total / values.length);
}

function integerMedian(values) {
  const ordered = values.slice().sort((a, b) => a - b);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) return ordered[middle];
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function percentile90(values) {
  const ordered = values.slice().sort((a, b) => a - b);
  const index = Math.floor((9 * ordered.length + 9) / 10) - 1;
  return ordered[Math.max(0, index)];
}

function renderState(race, registry, history) {
  const flag = race.initialized ? 1 : 0;
  return `OK STATE initialized=${flag} track=${race.track} laps=${race.laps} ` +
    `tick=${race.tick} cars=${registry.count()} gridded=${registry.griddedCount()} ` +
    `history=${history}`;
}

function renderRow(position, car) {
  return `ROW pos=${position} car=${car.carId} laps=${lapsOf(car)} ` +
    `progress=${car.dist % domain.TRACK_LEN} energy=${car.energy} status=${car.status}`;
}

function renderStandings(cars, topK) {
  const shown = cars.slice(0, topK);
  const lines = [`OK STANDINGS count=${shown.length}`];
  shown.forEach((car, index) => lines.push(renderRow(index + 1, car)));
  return lines.join("\n");
}

function evaluateMetrics(cars) {
  const values = cars.map((car) => car.dist);
  const mean = integerMean(values);
  const sorted = sortCars(cars, "total");
  return {
    cars: cars.length,
    active: cars.filter((car) => car.status === domain.STATUS_ACTIVE).length,
    finished: cars.filter((car) => car.status === domain.STATUS_FINISHED).length,
    retired: cars.filter((car) => car.status === domain.STATUS_RETIRED).length,
    mean,
    median: integerMedian(values),
    min: Math.min.apply(null, values),
    max: Math.max.apply(null, values),
    p90: percentile90(values),
    outliers: values.filter((value) => value < Math.floor(mean / 2)).length,
    leader: sorted[0].carId,
  };
}

function renderStats(cars) {
  const stats = evaluateMetrics(cars);
  return `OK STAT cars=${stats.cars} active=${stats.active} finished=${stats.finished} ` +
    `retired=${stats.retired} mean=${stats.mean} median=${stats.median} min=${stats.min} ` +
    `max=${stats.max} p90=${stats.p90} outliers=${stats.outliers} leader=${stats.leader}`;
}

module.exports = {
  integerMean, integerMedian, percentile90,
  renderState, renderRow, renderStandings, evaluateMetrics, renderStats,
};
