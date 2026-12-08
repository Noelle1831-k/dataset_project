"use strict";

function compareId(left, right) {
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}

function bestKey(racer) {
  return racer.best > 0 ? racer.best : 1000000000;
}

function compareRacers(left, right, mode) {
  let primary = 0;
  if (mode === "id") return compareId(left.id, right.id);
  if (mode === "best") primary = bestKey(left) - bestKey(right);
  else if (mode === "speed") primary = right.speed - left.speed;
  else if (mode === "grip") primary = right.grip - left.grip;
  else primary = right.points - left.points;
  return primary !== 0 ? primary : compareId(left.id, right.id);
}

function applyFilter(racers, options = {}) {
  const minSpeed = options.minSpeed || 0;
  const car = options.car || null;
  const top = options.top || 0;
  const sortKey = options.sortKey || "points";
  const selected = racers.filter((racer) => (
    racer.speed >= minSpeed && (car === null || racer.car === car)
  ));
  selected.sort((left, right) => compareRacers(left, right, sortKey));
  return top > 0 ? selected.slice(0, top) : selected;
}

function pageSize(racers, top) {
  return top > 0 ? racers.slice(0, top).length : racers.length;
}

module.exports = { applyFilter, pageSize };
