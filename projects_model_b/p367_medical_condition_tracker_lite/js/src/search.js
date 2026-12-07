"use strict";

const { bandFor, burden } = require("./domain");
const { compareIds } = require("./registry");

function compareRanked(left, right) {
  const leftBurden = burden(left);
  const rightBurden = burden(right);
  if (leftBurden !== rightBurden) {
    return rightBurden - leftBurden;
  }
  if (left.severity !== right.severity) {
    return right.severity - left.severity;
  }
  return compareIds(left.id, right.id);
}

function applyFilter(records, minSeverity, minDuration) {
  const matches = records.filter(
    (record) => record.severity >= minSeverity && record.duration >= minDuration
  );
  matches.sort((left, right) => {
    if (left.severity !== right.severity) {
      return right.severity - left.severity;
    }
    if (left.duration !== right.duration) {
      return right.duration - left.duration;
    }
    return compareIds(left.id, right.id);
  });
  return matches;
}

function rankBurden(records, topK) {
  const ordered = records.slice().sort(compareRanked);
  if (topK !== undefined && topK !== null && topK >= 0) {
    return ordered.slice(0, topK);
  }
  return ordered;
}

function renderFilter(records, minSeverity, minDuration) {
  const matches = applyFilter(records, minSeverity, minDuration);
  const lines = [`OK FILTER count=${matches.length}`];
  for (const record of matches) {
    lines.push(
      `ITEM id=${record.id} severity=${record.severity} duration=${record.duration} ` +
      `burden=${burden(record)} band=${bandFor(record.severity)}`
    );
  }
  return lines;
}

module.exports = { applyFilter, rankBurden, renderFilter, compareRanked };
