"use strict";
function rankCompare(left, right) {
  if (left.best !== right.best) return right.best - left.best;
  if (left.total !== right.total) return right.total - left.total;
  if (left.carId < right.carId) return -1;
  if (left.carId > right.carId) return 1;
  return 0;
}
function filterCars(cars, minScore = 0, carId = null) {
  return cars.filter((car) => {
    if (carId !== null && car.carId !== carId) return false;
    if (car.best < minScore) return false;
    return true;
  });
}
function leaderboard(cars, limit, minScore = 0, carId = null) {
  const selected = filterCars(cars, minScore, carId).sort(rankCompare);
  const rows = [];
  for (let index = 0; index < selected.length && index < limit; index += 1) {
    const car = selected[index];
    rows.push({ rank: index + 1, car: car.carId, best: car.best, total: car.total, runs: car.runs });
  }
  return rows;
}
function scoreSpan(cars) {
  if (cars.length === 0) return { min: 0, max: 0 };
  const values = cars.map((car) => car.best);
  return { min: Math.min(...values), max: Math.max(...values) };
}
module.exports = { rankCompare, filterCars, leaderboard, scoreSpan };
