"use strict";
const domain = require("./domain");

function filterByKind(repo, kind, limit) {
  const matches = repo.allShapes().filter((shape) => shape.kind === kind);
  const total = matches.length;
  const selected = limit === undefined ? matches : matches.slice(0, limit);
  return {
    total,
    lines: selected.map((shape) => domain.shapeLine(shape)),
  };
}

function selectLeaderboard(repo, count) {
  const ordered = repo.allShapes().sort((left, right) => {
    const areaDelta = domain.areaOf(right) - domain.areaOf(left);
    if (areaDelta !== 0) return areaDelta;
    if (right.fill !== left.fill) return right.fill - left.fill;
    return left.id - right.id;
  });
  const selected = ordered.slice(0, count);
  const lines = selected.map((shape, index) =>
    "RANK " + (index + 1) + " id=" + shape.id + " area=" +
    domain.areaOf(shape) + " fill=" + shape.fill);
  return { selected: selected.length, lines };
}

module.exports = { filterByKind, selectLeaderboard };
