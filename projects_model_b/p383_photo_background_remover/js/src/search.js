// Predicate filtering, lookup helpers and stable id ordering.

const { coverageBp, removedCount, subjectCount } = require("./metrics");

const SELECTORS = {
  coverage: (photo) => coverageBp(photo),
  subject: (photo) => subjectCount(photo),
  removed: (photo) => removedCount(photo),
  w: (photo) => photo.w,
  h: (photo) => photo.h,
};

const COMPARATORS = {
  "<": (left, right) => left < right,
  "<=": (left, right) => left <= right,
  ">": (left, right) => left > right,
  ">=": (left, right) => left >= right,
  "==": (left, right) => left === right,
};

function resolveKey(text) {
  if (text === undefined || text === null) {
    return null;
  }
  const key = text.toLowerCase();
  return Object.prototype.hasOwnProperty.call(SELECTORS, key) ? key : null;
}

function resolveOp(text) {
  if (text === undefined || text === null) {
    return null;
  }
  return Object.prototype.hasOwnProperty.call(COMPARATORS, text) ? text : null;
}

function matches(photo, key, op, value) {
  return COMPARATORS[op](SELECTORS[key](photo), value);
}

function filterPhotos(photos, key, op, value) {
  const hits = [];
  for (const photo of photos) {
    if (matches(photo, key, op, value)) {
      hits.push(photo.pid);
    }
  }
  hits.sort();
  return hits;
}

module.exports = { SELECTORS, COMPARATORS, resolveKey, resolveOp, matches, filterPhotos };
