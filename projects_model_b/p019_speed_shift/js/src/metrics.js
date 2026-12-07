// Statistical rollups and canonical output formatting.
'use strict';

const domain = require('./domain');

function numericValues(race) {
  const ids = Array.from(race.entrants.keys()).sort();
  return ids.map((carId) => race.entrants.get(carId).speed);
}

function meanOf(values) {
  let total = 0;
  for (const value of values) total += value;
  if (values.length === 0) return 0;
  return Math.floor(total / values.length);
}

function upperMedian(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((a, b) => a - b);
  return ordered[Math.floor(ordered.length / 2)];
}

function spread(values) {
  if (values.length === 0) return { min: 0, max: 0 };
  let min = values[0];
  let max = values[0];
  for (const value of values) {
    if (value < min) min = value;
    else if (value > max) max = value;
  }
  return { min, max };
}

function totalDistance(race) {
  let total = 0;
  for (const row of race.entrants.values()) total += row.dist;
  return total;
}

function leaderId(race) {
  let best = null;
  for (const row of race.entrants.values()) {
    if (best === null) {
      best = row;
    } else if (row.dist > best.dist) {
      best = row;
    } else if (row.dist === best.dist && row.speed > best.speed) {
      best = row;
    } else if (row.dist === best.dist && row.speed === best.speed && row.id < best.id) {
      best = row;
    }
  }
  return best === null ? '-' : best.id;
}

function evaluateMetrics(race) {
  const values = numericValues(race);
  const range = spread(values);
  return {
    ticks: race.tick,
    cars: race.entrants.size,
    mean: meanOf(values),
    median: upperMedian(values),
    min: range.min,
    max: range.max,
    leader: leaderId(race),
    dist: totalDistance(race),
  };
}

function renderStats(race) {
  if (race === null || race === undefined) return [domain.ERR.missing];
  if (race.entrants.size === 0) return [domain.ERR.empty];
  const m = evaluateMetrics(race);
  return [
    'STATS ' + race.id + ' ticks=' + m.ticks + ' cars=' + m.cars +
    ' mean=' + m.mean + ' median=' + m.median + ' min=' + m.min + ' max=' + m.max +
    ' leader=' + m.leader + ' dist=' + m.dist,
  ];
}

module.exports = { numericValues, meanOf, upperMedian, spread, totalDistance, leaderId, evaluateMetrics, renderStats };
