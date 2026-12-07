"use strict";

const KINDS = ["FILE", "DIR"];
const MAX_SIZE = 10 ** 15;
const ALERT_BYTES = 1000000;

function sizeInBounds(size) {
  return Number.isSafeInteger(size) && size >= 0 && size <= MAX_SIZE;
}

function createEntry(path, size, kind) {
  if (!path || path.length > 120) {
    return undefined;
  }
  if (!sizeInBounds(size) || !KINDS.includes(kind)) {
    return undefined;
  }
  return { path, size, kind };
}

function shouldAlert(entry) {
  return entry.size >= ALERT_BYTES;
}

module.exports = {
  KINDS,
  MAX_SIZE,
  ALERT_BYTES,
  sizeInBounds,
  createEntry,
  shouldAlert,
};
