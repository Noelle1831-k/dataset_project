"use strict";

const { classify } = require("./domain");

function scanRecords(registry, puzzle) {
  return registry.ordered().map((piece) => {
    const fit = classify(piece, puzzle);
    return { piece, points: fit.points, label: fit.label };
  });
}

function filterRecords(records, shape = null, status = null) {
  const wanted = status === null ? null : status.toUpperCase();
  return records.filter((record) => {
    if (shape !== null && record.piece.shape !== shape) return false;
    if (wanted !== null && record.label !== wanted) return false;
    return true;
  });
}

function compareIds(left, right) {
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}

function sortRecords(records, mode = "id") {
  const ordered = records.slice();
  ordered.sort((left, right) => {
    const a = left.piece;
    const b = right.piece;
    if (mode === "fit") {
      if (right.points !== left.points) return right.points - left.points;
      return compareIds(a.id, b.id);
    }
    if (mode === "x") {
      if (a.x !== b.x) return a.x - b.x;
      if (a.y !== b.y) return a.y - b.y;
      return compareIds(a.id, b.id);
    }
    if (mode === "y") {
      if (a.y !== b.y) return a.y - b.y;
      if (a.x !== b.x) return a.x - b.x;
      return compareIds(a.id, b.id);
    }
    return compareIds(a.id, b.id);
  });
  return ordered;
}

function topK(records, limit = null) {
  if (limit === null) return records.slice();
  return records.slice(0, limit);
}

module.exports = { scanRecords, filterRecords, sortRecords, topK };
