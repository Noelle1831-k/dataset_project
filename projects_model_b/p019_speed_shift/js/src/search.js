// Predicate filtering, multi-key ordering and top-K leaderboards.
'use strict';

const domain = require('./domain');

function compareIds(left, right) {
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}

function sortCars(cars) {
  const ordered = Array.from(cars);
  ordered.sort((a, b) => (b.top - a.top) || (b.grip - a.grip) || compareIds(a.id, b.id));
  return ordered;
}

function filterCars(cars, minTop, minGrip) {
  return sortCars(cars.filter((car) => car.top >= minTop && car.grip >= minGrip));
}

function standings(race) {
  const rows = Array.from(race.entrants.values());
  rows.sort((a, b) => (b.dist - a.dist) || (b.speed - a.speed) || compareIds(a.id, b.id));
  return rows;
}

function renderFilter(cars, minTop, minGrip) {
  const kept = filterCars(cars, minTop, minGrip);
  const lines = ['CARS ' + kept.length];
  for (const car of kept) {
    lines.push('CAR ' + car.id + ' ' + car.top + ' ' + car.accel + ' ' + car.grip);
  }
  return lines;
}

function renderBoard(race, limit) {
  if (race === null || race === undefined) return [domain.ERR.missing];
  const rows = standings(race);
  let cap = rows.length;
  if (limit !== null && limit !== undefined && limit < cap) cap = limit;
  const lines = ['BOARD ' + race.id + ' ' + cap];
  for (let index = 0; index < cap; index += 1) {
    const row = rows[index];
    const flag = row.finished ? 'FIN' : 'RUN';
    lines.push('P' + (index + 1) + ' ' + row.id + ' ' + row.dist + ' ' + row.speed + ' ' +
      row.gear + ' ' + row.laps + ' ' + flag);
  }
  return lines;
}

module.exports = { sortCars, filterCars, standings, renderFilter, renderBoard };
